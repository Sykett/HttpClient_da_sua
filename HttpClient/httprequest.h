#ifndef HTTPREQUEST_H_INCLUDED
#define HTTPREQUEST_H_INCLUDED

#include "httpmessage.h"

/**
 *  Ban tin yeu cau HTTP gui tu Client len Server
 */
class HttpRequest : public HttpMessage
{
private:
    string method;
    string uri;

public:
    HttpRequest();
    HttpRequest(const string& method, const string& uri);

    const string& getMethod() const { return method; }
    const string& getUri() const { return uri; }

    // Chuyen thanh chuoi theo chuan HTTP/1.1:
    // Request-Line, Headers, dong trong, Body
    virtual string toString() const;
};

#endif // HTTPREQUEST_H_INCLUDED
