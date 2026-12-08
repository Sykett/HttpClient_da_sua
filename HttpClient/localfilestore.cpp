#include "localfilestore.h"
#include <fstream>
#include <sstream>
#include <cstdio>
#include <sys/stat.h>
#include <sys/types.h>
#ifdef _WIN32
#include <direct.h>
#endif

LocalFileStore::LocalFileStore(const string& dir) : directory_(dir)
{
}

bool LocalFileStore::ensureDirectory()
{
    struct stat st;
    if(stat(directory_.c_str(), &st) == 0)
        return (st.st_mode & S_IFDIR) != 0;
#ifdef _WIN32
    return _mkdir(directory_.c_str()) == 0;
#else
    return mkdir(directory_.c_str(), 0755) == 0;
#endif
}

bool LocalFileStore::fileExists(const string& path)
{
    struct stat st;
    return stat(path.c_str(), &st) == 0;
}

string LocalFileStore::nextPath(const string& name)
{
    if(!ensureDirectory())
        return "";

    // Chi lay ten file cuoi, bo query va ky tu khong an toan
    string base = name;
    size_t q = base.find_first_of("?#");
    if(q != string::npos)
        base = base.substr(0, q);
    size_t slash = base.find_last_of("/\\");
    if(slash != string::npos)
        base = base.substr(slash + 1);
    for(size_t i = 0; i < base.size(); i++)
    {
        char c = base[i];
        if(c == ':' || c == '*' || c == '?' || c == '"' || c == '<' || c == '>' || c == '|')
            base[i] = '_';
    }
    if(base.empty() || base == "." || base == "..")
        base = "index.html";

    string stem = base, ext;
    size_t dot = base.find_last_of('.');
    if(dot != string::npos && dot > 0)
    {
        stem = base.substr(0, dot);
        ext = base.substr(dot);
    }

    string path = directory_ + "/" + base;
    int n = 1;
    while(fileExists(path))
    {
        ostringstream s;
        s << directory_ << "/" << stem << "_" << n++ << ext;
        path = s.str();
    }
    return path;
}

bool LocalFileStore::saveBody(const string& path, const string& data)
{
    ofstream f(path.c_str(), ios::out | ios::binary);
    if(!f.is_open())
        return false;
    f.write(data.data(), data.size());
    f.close();
    if(!f)
    {
        remove(path.c_str());
        return false;
    }
    return true;
}
