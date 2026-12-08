#ifndef HTTPCLIENT_H_INCLUDED
#define HTTPCLIENT_H_INCLUDED

#include "tcpclient.h"
#include "httprequest.h"
#include "httpresponse.h"

/**
 *  HTTP/1.1 Client: mot ket noi TCP cho moi request (non-persistent, khop voi Server Nhom 13).
 *  Cac ham loi (mat ket noi, phan hoi sai dinh dang) nem runtime_error / SocketException.
 */
class HttpClient : public TcpClient
{
private:
    bool keepAlive_;
    string host_;
    unsigned short port_;

public:
    HttpClient();

    // UC-C01: HTTP khong co ban tin chao nen ket noi xong la san sang
    bool open(const string& serverHost, unsigned short port = 8080);

    // UC-C02, UC-C06 (Server Nhom 13 tra 405), UC-C03, UC-C07
    HttpResponse get(const string& path);
    HttpResponse head(const string& path);
    HttpResponse post(const string& path, const string& body);   // form-urlencoded
    HttpResponse put(const string& path, const string& body);    // luu body thanh file

    // UC-C04
    void closeSession();

private:
    HttpRequest makeRequest(const string& method, const string& path);
    HttpResponse perform(HttpRequest& req);
    void sendRequest(const HttpRequest& req);
    HttpResponse readResponse(const string& method);
    string readLine();
    void readBodyByLength(string& body, size_t length);
    void readBodyUntilClose(string& body);
};

#endif // HTTPCLIENT_H_INCLUDED
