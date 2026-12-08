# Basestation frontend

React + TypeScript + Vite app for the Equinox 2 operator station. Camera feeds are received over LiveKit (WebRTC).

## Setup

Install the tools once (macOS):

```bash
curl -fsSL https://bun.sh/install | bash
brew install uv livekit livekit-cli ffmpeg
```

Then install the frontend's packages:

```bash
cd basestation/frontend
bun install
```

## Running

Each step runs in its own terminal tab. Leave them all running.

### 1. Backend and LiveKit

```bash
cd basestation/backend
bash run_backend.sh
```

This starts the token server on port 8080 and LiveKit on port 7880.

### 2. Frontend

```bash
cd basestation/frontend
bun run dev
```

Open http://localhost:5173. It must run on port 5173, because the backend only gives tokens to that address. If Vite says the port is in use, stop whatever else is on it (such as `cameras-mvp`).

### 3. Camera feeds

Each camera joins the LiveKit room `rover` under its own **identity**. A grid slot shows the feed whose identity matches its name, and shows "No signal" until one arrives. The names are set in each page's `<Cameras cameras={[...]} />`:

| Page      | Slot names                                                           |
| --------- | -------------------------------------------------------------------- |
| Drive     | `drive-front`, `drive-rear`, `drive-left`, `drive-right`             |
| Excavator | `excavator-bucket`, `drive-front`, `excavator-left`, `excavator-right` |

Every camera below needs two commands: `ffmpeg` to capture and encode it, then `lk` to publish it into the room. Start `ffmpeg` first, because it waits for `lk` to connect. Give each camera its own port (`16401`, `16402`, ...) and its own slot name.

#### Cameras on the Pi

The Pi only runs `ffmpeg`. `lk`, LiveKit and the tokens all stay on the basestation.

What the Pi needs:

- USB cameras that output MJPEG
- `ffmpeg` and `v4l-utils`: `sudo apt install ffmpeg v4l-utils`
- A network connection to the basestation (Ethernet if possible). Get the Pi's IP with `hostname -I`.

1. Find the cameras. Each USB camera usually lists two `/dev/video` devices; use the first one of each (often `/dev/video0`, `/dev/video2`, `/dev/video4`, `/dev/video6`).

   ```bash
   v4l2-ctl --list-devices
   ```

   To see the sizes and frame rates a camera supports:

   ```bash
   v4l2-ctl -d /dev/video0 --list-formats-ext
   ```

2. On the Pi, start `ffmpeg` for each camera. For the first camera on port `16401`:

   ```bash
   ffmpeg -f v4l2 -input_format mjpeg -video_size 640x480 -framerate 30 -i /dev/video0 \
     -an -c:v h264_v4l2m2m -pix_fmt yuv420p -b:v 2M -g 60 -bf 0 \
     -bsf:v dump_extra=freq=keyframe -listen 1 -f h264 tcp://0.0.0.0:16401
   ```

   `h264_v4l2m2m` is the Pi 4's hardware encoder. It doesn't accept x264 options such as `-profile:v baseline`. **A Pi 5 has no hardware H.264 encoder**: replace `-c:v h264_v4l2m2m` with `-c:v libx264 -preset ultrafast -tune zerolatency`.

3. On the basestation, with the backend running, publish each camera into its slot. Replace `<pi-ip>` with the Pi's IP:

   ```bash
   lk room join --url ws://127.0.0.1:7880 --api-key devkey --api-secret secret \
     --identity drive-front --fps 30 --publish h264://<pi-ip>:16401 rover
   ```

For the next camera, use `/dev/video2`, port `16402` and `--identity drive-rear`, and so on.

#### Cameras plugged into a Mac (for testing)

1. Find each camera's number. The built-in camera is usually `0`.

   ```bash
   ffmpeg -hide_banner -f avfoundation -list_devices true -i ""
   ```

2. Start `ffmpeg`. For camera `1` on port `16401`:

   ```bash
   ffmpeg -f avfoundation -framerate 25 -video_size 640x480 -i "1" \
     -c:v libx264 -preset ultrafast -tune zerolatency -x264-params sliced-threads=0 \
     -profile:v baseline -pix_fmt yuv420p -bf 0 -g 50 -b:v 2M \
     -bsf:v h264_mp4toannexb -listen 1 -f h264 tcp://127.0.0.1:16401
   ```

3. Publish it into a slot:

   ```bash
   lk room join --url ws://127.0.0.1:7880 --api-key devkey --api-secret secret \
     --identity drive-front --fps 25 --publish h264://127.0.0.1:16401 rover
   ```

For more cameras, change the camera number (`-i "0"`), the port (`16402`, in both commands) and the slot name (`drive-rear`).

#### Without any cameras

Publish LiveKit's demo video into a slot:

```bash
lk room join --url ws://127.0.0.1:7880 --api-key devkey --api-secret secret \
  --identity drive-front --publish-demo rover
```

#### `eq2-cameras` (the onboard program)

`onboard/cameras` is the team's program for the rover: it runs on the Pi and publishes straight to LiveKit. Install it with `onboard/cameras/pi-install.sh` (64-bit Raspberry Pi OS, trixie), then set `LIVEKIT_WS_URL=ws://<basestation-ip>:7880` and `LIVEKIT_AUTH_TOKEN` (see `onboard/cameras/env_setup.sh`; the token lasts 24 hours).

It doesn't fill the grid yet: it publishes every camera under one identity, `rover-camera`, with unnamed tracks, so no feed matches a slot name. Use the `ffmpeg` method above until that is changed.

#### Checking the feeds

To see which feeds have joined, run the following. Each camera should show `tracks: 1`.

```bash
lk room participants list rover --url http://127.0.0.1:7880 --api-key devkey --api-secret secret
```

### Troubleshooting

| Problem                                                      | Fix                                                                                                                                     |
| ------------------------------------------------------------ | --------------------------------------------------------------------------------------------------------------------------------------- |
| `dial tcp [::1]:7880: connect: connection refused`           | Use `127.0.0.1`, not `localhost`. LiveKit only listens on IPv4. If it still fails, the backend isn't running.                           |
| `Selected framerate ... is not supported by the device`      | Use one of the modes ffmpeg lists after the error for `-framerate` and `-video_size`.                                                   |
| Only the top strip of the video shows, and the rest is green | Keep `-x264-params sliced-threads=0`. Without it, `lk` shows only the first slice of each frame.                                        |
| Slot stays black                                             | A feed only appears from its next full frame, every 2 seconds with `-g 50`. If it stays black, restart that camera's `ffmpeg` and `lk`. |
| Slot says "No signal" but the camera shows `tracks: 1`       | The `--identity` doesn't match a slot name on that page. See the table under Camera feeds.                                              |
| Another feed drops out when a camera joins                   | Two feeds are using the same `--identity`. LiveKit disconnects the older one. Give each camera its own name.                            |
| `Unable to parse option value "baseline"` on the Pi          | Remove `-profile:v baseline` and other x264 options; `h264_v4l2m2m` doesn't accept them.                                                |

## Other scripts

| Command             | Does                                                                                 |
| ------------------- | ------------------------------------------------------------------------------------ |
| `bun run build`     | Type-checks and builds to `dist/`                                                    |
| `bun run lint`      | Runs oxlint                                                                          |
| `bun run test`      | Runs story tests in Chromium. Run `bunx playwright install chromium` the first time. |
| `bun run storybook` | Opens Storybook on port 6006                                                         |
