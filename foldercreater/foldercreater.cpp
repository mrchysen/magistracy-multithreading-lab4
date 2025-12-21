#include "foldercreater.h"

#ifdef _WIN32
    #include <direct.h>
    #define MKDIR(path) _mkdir(path)
#else
    #include <sys/stat.h>
    #define MKDIR(path) mkdir(path, 0755)
#endif

void create_folder(const char folder_name[]) {
    MKDIR(folder_name);
}