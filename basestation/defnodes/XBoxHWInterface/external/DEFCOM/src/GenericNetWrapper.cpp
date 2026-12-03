#include "comms/GenericNetWrapper.hpp"
#include <iostream>
#include <string>
#include <cstring>
#include <ctime>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>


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
            throw std::runtime_error("Timeout awaiting Message");
        }
        // otherwise Connection closed
        this->closeCon(); 
        return nullptr; 
        
    }

    //Update the statistics
    info.TotalRecv += rec;
    info.LastPacket = time(nullptr);
    return buffer;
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
}

ConnInfo GenericNetWrapper::report(){
    return info;
}

void GenericNetWrapper::setPriority(int priority) {
    if (priority > 7){
        throw std::runtime_error("Priority must be between 0 and 7");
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
