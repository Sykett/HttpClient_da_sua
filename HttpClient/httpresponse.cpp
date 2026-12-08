#include "httpresponse.h"
#include <sstream>

HttpResponse::HttpResponse() : statusCode(0)
{
}

HttpResponse::HttpResponse(int code, const string& r) : statusCode(code), reason(r)
{
}

string HttpResponse::toString() const
{
    ostringstream s;
    s << version << " " << statusCode << " " << reason << "\r\n";
    for(HeaderMap::const_iterator it = headers.begin(); it != headers.end(); ++it)
        s << it->first << ": " << it->second << "\r\n";
    s << "\r\n";
    s << body;
    return s.str();
}
