#include "httpmessage.h"
#include <cctype>

bool HeaderKeyLess::operator()(const string& a, const string& b) const
{
    size_t n = a.size() < b.size() ? a.size() : b.size();
    for(size_t i = 0; i < n; i++)
    {
        int ca = tolower((unsigned char)a[i]);
        int cb = tolower((unsigned char)b[i]);
        if(ca != cb)
            return ca < cb;
    }
    return a.size() < b.size();
}

HttpMessage::HttpMessage()
{
    version = "HTTP/1.1";
}

HttpMessage::~HttpMessage()
{
}

void HttpMessage::setHeader(const string& key, const string& value)
{
    headers[key] = value;
}

string HttpMessage::getHeader(const string& key) const
{
    HeaderMap::const_iterator it = headers.find(key);
    if(it == headers.end())
        return "";
    return it->second;
}

bool HttpMessage::hasHeader(const string& key) const
{
    return headers.find(key) != headers.end();
}
