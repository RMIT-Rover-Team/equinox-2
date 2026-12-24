#include "comms/GenericNetWrapper.hpp"
#include <iostream>
#include <string>
#include <cstring>
#include <ctime>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <stdint.h>
#include "DefComExceptions.hpp"


bool GenericNetWrapper::senddat(unsigned char* data, int bufsize) {
        ssize_t sent = send(sockfd, data, bufsize, 0);
        if (sent <= 0) { 
            this->closeCon(); 
            return false; 
        }
        
        //Update the statistics
        info.TotalSent += sent;
        return true;
    }

unsigned char* GenericNetWrapper::getdat(int bufsize) {
    //If the buffer doesnt exist, create it
    if (buffer == nullptr) {
        buffer = new unsigned char[bufsize]; // Look Jonathan, I'm not using malloc this time!!!
    }

    memset(buffer, 0, bufsize);

    ssize_t rec = recv(sockfd, buffer, bufsize, 0);
    if (rec <= 0) { 
        if ((errno == EAGAIN) || (errno == EWOULDBLOCK)){ // This is a timeout so we flag it
            throw TimeoutException();
        }
        // otherwise Connection closed
        this->closeCon(); 
        return nullptr; 
        
    }

    //Update the statistics
    info.TotalRecv += rec;
    info.LastPacket = time(nullptr);
    lastSize = rec;
    return buffer;
}

// Extended buffer modes
bool GenericNetWrapper::exsenddat(unsigned char* data, int bufsize)
{
    size_t offset = 0;

    while (offset < bufsize)
    {
        size_t chunk = std::min<uint64_t>(1500, bufsize - offset);

        if (!senddat(data + offset, chunk))
        {
            return false;
        }

        offset += chunk;
    }

    return true;
}

unsigned char* GenericNetWrapper::exgetdat(int maxSize)
{
    uint64_t length = 0;

    if (extbuffer == nullptr)
        extbuffer = new unsigned char[maxSize];

    // Read payload
    uint64_t remaining = maxSize;
    uint8_t* p = extbuffer;

    while (remaining > 0)
    {
        ssize_t r = recv(sockfd, p, remaining, 0);

        if (r <= 0)
        {
            if ((errno == EAGAIN) || (errno == EWOULDBLOCK)){ // This is a timeout so we flag it
                throw TimeoutException();
            }

            closeCon();
            return nullptr;
        }

        p += r;
        remaining -= r;
    }

    lastSize = length;
    info.TotalRecv += length + sizeof(length);
    info.LastPacket = time(nullptr);

    return extbuffer;
}

void GenericNetWrapper::closeCon() {
    if (info.Alive) {
        close(sockfd);
        info.Alive = false;
    }

    //If the buffer still exists, delete it
    if (buffer != nullptr) {
        delete[] buffer;
        buffer = nullptr;
    }

    if (extbuffer != nullptr) {
        delete[] extbuffer;
        extbuffer = nullptr;
    }
}

ConnInfo GenericNetWrapper::report(){
    return info;
}

void GenericNetWrapper::setPriority(int priority) {
    if (priority > 7){
        throw PriorityException();
    }
    // Set the priority
    unsigned char tos = priMap[priority];
    setsockopt(this->sockfd, IPPROTO_IP, IP_TOS, &tos, sizeof(tos));
}

void GenericNetWrapper::setTimeout(int ms){
    struct timeval timeout;
    timeout.tv_sec = ms / 1000;
    timeout.tv_usec = (ms % 1000) * 1000; // Remaining usec from ms

    setsockopt(this->sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

}
