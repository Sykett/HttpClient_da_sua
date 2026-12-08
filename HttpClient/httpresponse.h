#ifndef HTTPRESPONSE_H_INCLUDED
#define HTTPRESPONSE_H_INCLUDED

#include "httpmessage.h"

/**
 *  Ban tin phan hoi HTTP nhan tu Server
 */
class HttpResponse : public HttpMessage
{
private:
    int statusCode;
    string reason;

public:
    HttpResponse();
    HttpResponse(int code, const string& reason);

    int getStatusCode() const { return statusCode; }
    const string& getReason() const { return reason; }
    void setStatus(int code, const string& r) { statusCode = code; reason = r; }

    // Status-Line, Headers, dong trong, Body
    virtual string toString() const;
};

#endif // HTTPRESPONSE_H_INCLUDED
