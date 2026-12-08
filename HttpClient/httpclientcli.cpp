#include "httpclientcli.h"
#include <iostream>
#include <cstdlib>
#include <fstream>
#include <sstream>

HttpClientCLI::HttpClientCLI() : CmdLineInterface("http>")
{
    initCmd();
}

void HttpClientCLI::initCmd()
{
    addCmd("open",  CLI_CAST(&HttpClientCLI::doOpen));
    addCmd("get",   CLI_CAST(&HttpClientCLI::doGet));
    addCmd("head",  CLI_CAST(&HttpClientCLI::doHead));
    addCmd("post",  CLI_CAST(&HttpClientCLI::doPost));
    addCmd("put",   CLI_CAST(&HttpClientCLI::doPut));
    addCmd("close", CLI_CAST(&HttpClientCLI::doClose));
    addCmd("help",  CLI_CAST(&HttpClientCLI::doHelp));
}

/*
    open <server> [<port>]      (UC-C01)
*/
void HttpClientCLI::doOpen(char* cmd_argv[], int cmd_argc)
{
    if(cmd_argc != 2 && cmd_argc != 3)
    {
        cout << "Loi cu phap. Dung: open <server> [<port>]" << endl;
        return;
    }
    if(client_.isConnected())
    {
        cout << "Dang co ket noi. Hay dung lenh close truoc." << endl;
        return;
    }
    unsigned short port = 8080;
    if(cmd_argc == 3)
    {
        int p = atoi(cmd_argv[2]);
        if(p <= 0 || p > 65535)
        {
            cout << "Loi cu phap: cong khong hop le." << endl;
            return;
        }
        port = (unsigned short)p;
    }
    if(client_.open(cmd_argv[1], port))
        cout << "Server san sang nhan request." << endl;
    else
        cout << "Loi ket noi. Chua ket noi toi Server." << endl;
}

void HttpClientCLI::printStatusAndHeaders(const HttpResponse& res)
{
    cout << res.getVersion() << " " << res.getStatusCode() << " " << res.getReason() << endl;
    const HeaderMap& h = res.getHeaders();
    for(HeaderMap::const_iterator it = h.begin(); it != h.end(); ++it)
        cout << it->first << ": " << it->second << endl;
}

/*
    get <path>      (UC-C02, mo rong UC-C05)
*/
void HttpClientCLI::doGet(char* cmd_argv[], int cmd_argc)
{
    if(cmd_argc != 2)
    {
        cout << "Loi cu phap. Dung: get <path>" << endl;
        return;
    }
    if(!client_.isConnected())
    {
        cout << "Chua ket noi. Hay dung lenh open truoc." << endl;
        return;
    }
    try
    {
        HttpResponse res = client_.get(cmd_argv[1]);
        printStatusAndHeaders(res);
        if(res.getStatusCode() == 200 && !res.getBody().empty())
            askAndSave(cmd_argv[1], res);
        if(!client_.isConnected())
            cout << "(Ket noi da dong, dung open de ket noi lai)" << endl;
    }
    catch(exception& e)
    {
        cout << "Loi: " << e.what() << endl;
        cout << "Ket noi da dong. Chua ket noi toi Server." << endl;
    }
}

// UC-C05
void HttpClientCLI::askAndSave(const string& path, const HttpResponse& res)
{
    string answer;
    cout << "Luu noi dung (" << res.getBody().size() << " byte)? (y/n): ";
    getline(cin, answer);
    if(answer.empty() || (answer[0] != 'y' && answer[0] != 'Y'))
        return;

    string file = store_.nextPath(path);
    if(file.empty())
    {
        cout << "Loi: khong tao duoc thu muc luu " << store_.directory() << endl;
        return;
    }
    if(store_.saveBody(file, res.getBody()))
        cout << "Da luu: " << file << endl;
    else
        cout << "Loi: khong ghi duoc file " << file << endl;
}

/*
    head <path>     (UC-C06)
*/
void HttpClientCLI::doHead(char* cmd_argv[], int cmd_argc)
{
    if(cmd_argc != 2)
    {
        cout << "Loi cu phap. Dung: head <path>" << endl;
        return;
    }
    if(!client_.isConnected())
    {
        cout << "Chua ket noi. Hay dung lenh open truoc." << endl;
        return;
    }
    try
    {
        HttpResponse res = client_.head(cmd_argv[1]);
        printStatusAndHeaders(res);
        if(!client_.isConnected())
            cout << "(Ket noi da dong, dung open de ket noi lai)" << endl;
    }
    catch(exception& e)
    {
        cout << "Loi: " << e.what() << endl;
        cout << "Ket noi da dong. Chua ket noi toi Server." << endl;
    }
}

/*
    post <path>     (UC-C03)
    Nhap du lieu dang name=..&email=..&age=.. (co the tach nhieu dong, se duoc
    noi bang '&'), ket thuc bang dong chi co dau cham
*/
void HttpClientCLI::doPost(char* cmd_argv[], int cmd_argc)
{
    if(cmd_argc != 2)
    {
        cout << "Loi cu phap. Dung: post <path>" << endl;
        return;
    }
    if(!client_.isConnected())
    {
        cout << "Chua ket noi. Hay dung lenh open truoc." << endl;
        return;
    }

    cout << "Nhap du lieu, ket thuc bang dong chi co dau cham (.):" << endl;
    string line, data;
    bool first = true;
    while(getline(cin, line) && line != ".")
    {
        if(line.empty())
            continue;
        if(!first)
            data += "&";
        data += line;
        first = false;
    }
    if(first)
    {
        cout << "Khong co du lieu. Huy lenh post." << endl;
        return;
    }

    try
    {
        HttpResponse res = client_.post(cmd_argv[1], data);
        cout << res.getVersion() << " " << res.getStatusCode() << " " << res.getReason() << endl;
        if(!res.getBody().empty())
            cout << res.getBody() << endl;
        if(!client_.isConnected())
            cout << "(Ket noi da dong, dung open de ket noi lai)" << endl;
    }
    catch(exception& e)
    {
        cout << "Loi: " << e.what() << endl;
        cout << "Ket noi da dong. Chua ket noi toi Server." << endl;
    }
}

/*
    put <path> [<file>]     (UC-C07)
    Gui noi dung len Server de luu thanh file tai <path> trong thu muc goc cua Server.
    Co <file>: doc noi dung tu file cuc bo; khong co: nhap tay, ket thuc bang dong dau cham.
*/
void HttpClientCLI::doPut(char* cmd_argv[], int cmd_argc)
{
    if(cmd_argc != 2 && cmd_argc != 3)
    {
        cout << "Loi cu phap. Dung: put <path> [<file>]" << endl;
        return;
    }
    if(!client_.isConnected())
    {
        cout << "Chua ket noi. Hay dung lenh open truoc." << endl;
        return;
    }

    string data;
    if(cmd_argc == 3)
    {
        ifstream in(cmd_argv[2], ios::binary);
        if(!in)
        {
            cout << "Loi: khong doc duoc file " << cmd_argv[2] << endl;
            return;
        }
        ostringstream ss;
        ss << in.rdbuf();
        data = ss.str();
    }
    else
    {
        cout << "Nhap noi dung, ket thuc bang dong chi co dau cham (.):" << endl;
        string line;
        bool first = true;
        while(getline(cin, line) && line != ".")
        {
            if(!first)
                data += "\n";
            data += line;
            first = false;
        }
        if(first)
        {
            cout << "Khong co du lieu. Huy lenh put." << endl;
            return;
        }
    }

    try
    {
        HttpResponse res = client_.put(cmd_argv[1], data);
        cout << res.getVersion() << " " << res.getStatusCode() << " " << res.getReason() << endl;
        if(!res.getBody().empty())
            cout << res.getBody() << endl;
        if(!client_.isConnected())
            cout << "(Ket noi da dong, dung open de ket noi lai)" << endl;
    }
    catch(exception& e)
    {
        cout << "Loi: " << e.what() << endl;
        cout << "Ket noi da dong. Chua ket noi toi Server." << endl;
    }
}

/*
    close           (UC-C04)
*/
void HttpClientCLI::doClose(char* cmd_argv[], int cmd_argc)
{
    if(cmd_argc != 1)
    {
        cout << "Loi cu phap. Dung: close" << endl;
        return;
    }
    if(!client_.isConnected())
    {
        cout << "Khong co ket noi de dong." << endl;
        return;
    }
    client_.closeSession();
    cout << "Da dong ket noi." << endl;
}

void HttpClientCLI::doHelp(char* cmd_argv[], int cmd_argc)
{
    cout << "Cac lenh duoc ho tro:" << endl;
    cout << "- open <server> [<port>]   Mo ket noi toi HTTP server (mac dinh cong 8080)" << endl;
    cout << "- get <path>               Lay tai nguyen (Server Nhom 13 tra 405: chi ho tro POST, PUT)" << endl;
    cout << "- head <path>              Lay header cua tai nguyen, khong tai body" << endl;
    cout << "- post <path>              Gui form name=..&email=..&age=.. (vd: post /api/submit)" << endl;
    cout << "- put <path> [<file>]      Gui noi dung/file len server de luu (vd: put /docs/a.txt)" << endl;
    cout << "- close                    Dong ket noi hien tai" << endl;
    cout << "- help                     Tro giup" << endl;
    cout << "- quit                     Ket thuc chuong trinh" << endl;
}
