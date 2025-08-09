//super basic from perplexity to help get concepts

#include <iostream>
#include <winsock.h>
#include <iostream>

#pragma comment(lib, "Ws2_32.lib") //lings with the library

using namespace std;

int main(){

    const int PORT = 54000;
    const int bufferLength = 4096;
    char buffer[bufferLength];
    char newlinebuffer[2];
    newlinebuffer[0] = '\n', newlinebuffer[1] = '\0';


    //Initialize Winsock
    WSADATA wsaData;
    int wsaResult = WSAStartup(MAKEWORD(2,2), &wsaData);
    if (wsaResult != 0) {
        cerr << "WSAStartup failed: " << wsaResult << "\n";
       return 1; // I want 0 to be failur?
    }
    else {
        cout << "WSAStartup Success: " << endl;

    }

    //create a socket
    SOCKET serverSocket = socket (AF_INET,SOCK_STREAM, IPPROTO_TCP);
    if (serverSocket == INVALID_SOCKET) {
        cerr << "error making socket: " << WSAGetLastError << endl;
        WSACleanup();
       return 1; // 0 is failure?
    }


    //Bind Socket to IP/ port
    sockaddr_in serverHint;
    ZeroMemory(&serverHint, sizeof(serverHint));
    serverHint.sin_family = AF_INET;
    serverHint.sin_port = htons(PORT);
    serverHint.sin_addr.s_addr = INADDR_ANY; //0.0.0.0

    if(bind(serverSocket, (sockaddr*)&serverHint, sizeof(serverHint)) == SOCKET_ERROR){
        cerr << "Bind failed: " << WSAGetLastError() << "\n";
        closesocket(serverSocket);
        WSACleanup();
       return 1;
    }
    else{
        cout << "Bind Success!" << endl;
    }

    //listen on the socket
    if (listen(serverSocket, SOMAXCONN) == SOCKET_ERROR){
        cerr << "Listen Failed " << WSAGetLastError() << endl;
        closesocket(serverSocket);
        WSACleanup();
       return 1; // 1 is more consistent with other networking fail code
    }

    cout << "Server listening on port: " << PORT << endl;

    // Accept a client socket


    sockaddr_in client;
    int clientSize = sizeof(client);
    SOCKET clientSocket = accept(serverSocket, (sockaddr*)&client, &clientSize);
        //the last argument doesn't make sense to me
    if (clientSocket == INVALID_SOCKET){
        cerr << "Accept failed: " << WSAGetLastError() << endl;
        closesocket(serverSocket); // why close the serversocket
        WSACleanup();
        return 1;
    };


    //Send a messae to the client
    const char* welcomeMSG = "Hello from the server!";
    int sendResult = send(clientSocket, welcomeMSG, (int)strlen(welcomeMSG),0);
    if(sendResult == SOCKET_ERROR){
        cerr << "Send failed: " << WSAGetLastError() << endl;
    }

    // loop and repeat
    while(true){
        ZeroMemory(buffer, bufferLength);

        int bytesReceived = recv(clientSocket, buffer, bufferLength, 0);
        if (bytesReceived == SOCKET_ERROR) {
            cerr << "receive failed: " << WSAGetLastError << endl;
            break;
        }
        if (bytesReceived == 0){
            cout << "Connection closed by client"<<endl;
            break;
        }

        //stripping escape characters and replacing with \0
        int bufferLength = strlen(buffer);

        for(int i = 0; i < bufferLength; i++){
            if(buffer[bufferLength-i]== '\r' || buffer[bufferLength-i]== '\n'){
                buffer[bufferLength-i] = '\0';
            }
        }

        //buffer[bytesReceived-1] = '\0'; //null terminate for c string
        cout << "Received: " << buffer << "\n";

        //check exit
        if(strcmp(buffer, "exit") == 0){
            cout << "client request exit" << endl;
            break;
        }

        //cout << "strcmp: " << strcmp << endl;
        //cout << "Length of sent message: " << strlen(buffer) << endl;
            //checking if it's adding additional character break

       //  cout << bytesReceived << endl;
        //echo

        int sendEcho = send(clientSocket, buffer, bytesReceived, 0);
            sendEcho = send(clientSocket, newlinebuffer, 2, 0);
        if (sendEcho == SOCKET_ERROR){
            cerr << "Send failed: " << WSAGetLastError << endl;
            break;
        }


    }
    
    //close socket
    closesocket(clientSocket);
    closesocket(serverSocket);

    WSACleanup();

    return 0;
}
