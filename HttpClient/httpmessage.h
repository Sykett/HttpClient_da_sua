#ifndef HTTPMESSAGE_H_INCLUDED
#define HTTPMESSAGE_H_INCLUDED

#include <string>
#include <map>

using namespace std;

// So sanh key header khong phan biet hoa thuong
struct HeaderKeyLess
{
    bool operator()(const string& a, const string& b) const;
};

typedef map<string, string, HeaderKeyLess> HeaderMap;

/**
 *  Lop cha chung cua ban tin HTTP (HttpRequest, HttpResponse)
 */
class HttpMessage
{
protected:
    string version;
    HeaderMap headers;
    string body;

public:
    HttpMessage();
    virtual ~HttpMessage();

    void setVersion(const string& v) { version = v; }
    const string& getVersion() const { return version; }

    void setHeader(const string& key, const string& value);
    string getHeader(const string& key) const;
    bool hasHeader(const string& key) const;
    const HeaderMap& getHeaders() const { return headers; }

    void setBody(const string& data) { body = data; }
    const string& getBody() const { return body; }

    virtual string toString() const = 0;
};

#endif // HTTPMESSAGE_H_INCLUDED
