#ifndef HTTPCLIENTCLI_H_INCLUDED
#define HTTPCLIENTCLI_H_INCLUDED

#include "cli.h"
#include "httpclient.h"
#include "localfilestore.h"

class HttpClientCLI : public CmdLineInterface
{
private:
    HttpClient client_;
    LocalFileStore store_;

public:
    HttpClientCLI();
    virtual void initCmd();

private:
    void doOpen(char* cmd_argv[], int cmd_argc);
    void doGet(char* cmd_argv[], int cmd_argc);
    void doHead(char* cmd_argv[], int cmd_argc);
    void doPost(char* cmd_argv[], int cmd_argc);
    void doPut(char* cmd_argv[], int cmd_argc);
    void doClose(char* cmd_argv[], int cmd_argc);
    void doHelp(char* cmd_argv[], int cmd_argc);

    void printStatusAndHeaders(const HttpResponse& res);
    void askAndSave(const string& path, const HttpResponse& res);
};

#endif // HTTPCLIENTCLI_H_INCLUDED
