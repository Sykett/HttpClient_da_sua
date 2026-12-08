#include "httprequest.h"

HttpRequest::HttpRequest()
{
}

HttpRequest::HttpRequest(const string& m, const string& u) : method(m), uri(u)
{
}

string HttpRequest::toString() const
{
    string s = method + " " + uri + " " + version + "\r\n";
    for(HeaderMap::const_iterator it = headers.begin(); it != headers.end(); ++it)
        s += it->first + ": " + it->second + "\r\n";
    s += "\r\n";
    s += body;
    return s;
}
