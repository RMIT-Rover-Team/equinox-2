import { useCallback, useEffect, useContext } from 'react';
import { SocketContext } from './SocketContext';

/**
 * Hook to get data from a topic. Wraps useSyncExternalStore with subscribe and snapshot functions.
 * @param topic Name of topic to publish to.
 * @returns Returns the JSON object if found, otherwise returns undefined.
 */
export function usePublisher<T extends Object>(topic: string) {
	const client = useContext(SocketContext);
	if (!client) throw new Error('usePublisher must be used inside <SocketProvider>');

  useEffect(() => client.subscribe(topic, () => { }), [client, topic]); // keep topic open while mounted, but dont do nathan

	return useCallback((msg: T) => client.send(topic, msg), [client, topic]);
}
