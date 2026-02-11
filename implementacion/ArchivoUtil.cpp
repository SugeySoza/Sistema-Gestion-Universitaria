#include "../cabeceras/ArchivoUtil.h"
#include <sstream>

namespace ArchivoUtil
{
    bool dividirEn3(const std::string& linea, char sep, std::string& a, std::string& b, std::string& c)
    {
        std::stringstream ss(linea);
        if (!std::getline(ss, a, sep)) return false;
        if (!std::getline(ss, b, sep)) return false;
        if (!std::getline(ss, c, sep)) return false;
        return true;
    }

    bool dividirEn2(const std::string& linea, char sep, std::string& a, std::string& b)
    {
        std::stringstream ss(linea);
        if (!std::getline(ss, a, sep)) return false;
        if (!std::getline(ss, b, sep)) return false;
        return true;
    }
}
