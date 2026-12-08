#ifndef LOCALFILESTORE_H_INCLUDED
#define LOCALFILESTORE_H_INCLUDED

#include <string>

using namespace std;

/**
 *  Quan ly thu muc luu va ghi body ra file (UC-C05)
 */
class LocalFileStore
{
private:
    string directory_;

public:
    LocalFileStore(const string& dir = "downloads");

    const string& directory() const { return directory_; }

    // Tao ten file an toan trong thu muc luu, khong ghi de file cu.
    // Tra ve chuoi rong neu thu muc khong tao duoc.
    string nextPath(const string& name);

    // Ghi data ra file; loi thi xoa file ghi do va tra ve false
    bool saveBody(const string& path, const string& data);

private:
    bool ensureDirectory();
    static bool fileExists(const string& path);
};

#endif // LOCALFILESTORE_H_INCLUDED
