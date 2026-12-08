#include "httpclient.h"
#include <sstream>
#include <stdexcept>
#include <cstdlib>
#include <cctype>

HttpClient::HttpClient() : keepAlive_(false), port_(8080)
{
}

bool HttpClient::open(const string& serverHost, unsigned short port)
{
    bool ok = TcpClient::open(serverHost, port);
    if(ok)
    {
        host_ = serverHost;
        port_ = port;
    }
    return ok;
}

HttpRequest HttpClient::makeRequest(const string& method, const string& path)
{
    HttpRequest req(method, path);
    string hostHeader = host_;
    if(port_ != 80)
    {
        ostringstream s;
        s << host_ << ":" << port_;
        hostHeader = s.str();
    }
    req.setHeader("Host", hostHeader);
    req.setHeader("Connection", keepAlive_ ? "keep-alive" : "close");
    return req;
}

HttpResponse HttpClient::get(const string& path)
{
    HttpRequest req = makeRequest("GET", path);
    return perform(req);
}

HttpResponse HttpClient::head(const string& path)
{
    HttpRequest req = makeRequest("HEAD", path);
    return perform(req);
}

HttpResponse HttpClient::post(const string& path, const string& body)
{
    HttpRequest req = makeRequest("POST", path);
    ostringstream len;
    len << body.size();
    req.setHeader("Content-Type", "application/x-www-form-urlencoded");
    req.setHeader("Content-Length", len.str());
    req.setBody(body);
    return perform(req);
}

HttpResponse HttpClient::put(const string& path, const string& body)
{
    HttpRequest req = makeRequest("PUT", path);
    ostringstream len;
    len << body.size();
    req.setHeader("Content-Type", "application/octet-stream");
    req.setHeader("Content-Length", len.str());
    req.setBody(body);
    return perform(req);
}

void HttpClient::closeSession()
{
    TcpClient::close();
}

HttpResponse HttpClient::perform(HttpRequest& req)
{
    if(!connected)
        throw runtime_error("Chua ket noi toi Server");
    try
    {
        sendRequest(req);
        HttpResponse res = readResponse(req.getMethod());
        // Server bao dong ket noi sau response -> cap nhat trang thai
        string conn = res.getHeader("Connection");
        if(conn.size() >= 5 && (conn[0] == 'c' || conn[0] == 'C') && (conn[1] == 'l' || conn[1] == 'L'))
            closeSession();
        return res;
    }
    catch(...)
    {
        // Mat ket noi / loi: giai phong socket cuc bo, cap nhat trang thai
        closeSession();
        throw;
    }
}

void HttpClient::sendRequest(const HttpRequest& req)
{
    localsocket.send(req.toString());
}

// Doc 1 dong (bo CRLF). Nem loi neu Server dong ket noi.
string HttpClient::readLine()
{
    char buf[8192];
    int n = localsocket.recvLine(buf, sizeof(buf));
    if(n <= 0)
        throw runtime_error("Server dong ket noi dot ngot");
    while(n > 0 && (buf[n-1] == '\n' || buf[n-1] == '\r'))
        n--;
    return string(buf, n);
}

void HttpClient::readBodyByLength(string& body, size_t length)
{
    char buf[4096];
    size_t remain = length;
    body.reserve(length);
    while(remain > 0)
    {
        size_t want = remain < sizeof(buf) ? remain : sizeof(buf);
        int n = localsocket.recv(buf, (int)want);
        if(n <= 0)
            throw runtime_error("Mat ket noi khi dang doc body");
        body.append(buf, n);
        remain -= n;
    }
}

void HttpClient::readBodyUntilClose(string& body)
{
    char buf[4096];
    int n;
    while((n = localsocket.recv(buf, sizeof(buf))) > 0)
        body.append(buf, n);
    closeSession(); // khong co Content-Length: Server dong ket noi de ket thuc body
}

HttpResponse HttpClient::readResponse(const string& method)
{
    // 1. Status line: HTTP/1.1 200 OK
    string line = readLine();
    size_t sp1 = line.find(' ');
    if(sp1 == string::npos || line.compare(0, 5, "HTTP/") != 0)
        throw runtime_error("Status line khong hop le: " + line);
    size_t sp2 = line.find(' ', sp1 + 1);
    string codeStr = (sp2 == string::npos) ? line.substr(sp1 + 1) : line.substr(sp1 + 1, sp2 - sp1 - 1);
    int code = atoi(codeStr.c_str());
    string reason = (sp2 == string::npos) ? "" : line.substr(sp2 + 1);

    HttpResponse res(code, reason);
    res.setVersion(line.substr(0, sp1));

    // 2. Headers den dong trong
    while(true)
    {
        line = readLine();
        if(line.empty())
            break;
        size_t colon = line.find(':');
        if(colon == string::npos)
            continue;
        string key = line.substr(0, colon);
        size_t vs = colon + 1;
        while(vs < line.size() && (line[vs] == ' ' || line[vs] == '\t'))
            vs++;
        res.setHeader(key, line.substr(vs));
    }

    // 3. Body (HEAD, 1xx, 204, 304 khong co body)
    if(method == "HEAD" || (code >= 100 && code < 200) || code == 204 || code == 304)
        return res;

    string body;
    if(res.hasHeader("Content-Length"))
    {
        long len = atol(res.getHeader("Content-Length").c_str());
        if(len > 0)
            readBodyByLength(body, (size_t)len);
    }
    else
    {
        readBodyUntilClose(body);
    }
    res.setBody(body);
    return res;
}
