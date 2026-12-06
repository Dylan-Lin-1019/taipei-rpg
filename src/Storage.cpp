#include "Storage.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>

void storageInit()
{
    EM_ASM(
        FS.mkdir('/save');
        FS.mount(IDBFS, {}, '/save');
        FS.syncfs(true, function(err) {});
    );
}

string storageSavePath() { return "/save/savegame.txt"; }

void storageAfterSave()
{
    EM_ASM(FS.syncfs(false, function(err) {}););
}

#else

void storageInit() {}
string storageSavePath() { return "savegame.txt"; }
void storageAfterSave() {}

#endif
