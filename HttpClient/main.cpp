#include <iostream>
#include "httpclientcli.h"
using namespace std;

int main()
{
    cout << "Hello HTTP world!" << endl;
    HttpClientCLI cli;
    cli.run();
    return 0;
}
