#include "cluster.h"
#include "filesys/master.h"
#include "master.h"
#include "memory/memory.h"
#include "string.hpp"

FileInfo fat12_open_file(FilePath path, FileUsagePermissions permissions)
{
    Entry *entry = (Entry *)allocate_bytes(sizeof(Entry));
    FindEntryStatus status = find_entry_by_path(path, entry);

    if (status != FINDENTRY_FOUND)
    {
        free_mem(entry);
        return (FileInfo){
            .Success = 0,
        };
    }

    return (FileInfo){
        .Success = 1,

        .Path = path,
        .Name = dupe_string(entry->Name.Name, 8),
        .Extension = dupe_string(entry->Name.FileExtension, 3),

        .Permissions = permissions,

        .FileSize = entry->FileSize,

        .Internal = (void *)entry,
    };
}

void fat12_close_file(FileInfo file)
{
    if (!file.Success)
    {
        return;
    }

    destroy_string(file.Name);
    destroy_string(file.Extension);

    free_mem((void *)file.Internal);
}

_Bool fat12_load_all(FileInfo file, char *buffer)
{
    load_entire_entry((Entry *)file.Internal, buffer);

    return 1;
}