#include "filesys/master.h"
#include "cluster.h"
#include "master.h"
#include "memory/memory.h"
#include "string.hpp"
#include <stdbool.h>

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

    StringView fullName = dupe_string(entry->Name.FullName, 11);
    StringView fileName = split_string(fullName, 8, 0);
    StringView fileExtension = split_string(fullName, 8, 1);

    return (FileInfo){
        .Success = 1,

        .Path = dupe_string_terminating(path),
        .Name = fileName,
        .Extension = fileExtension,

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

    destroy_string(file.Path);
    destroy_string(file.Name);

    free_mem((void *)file.Internal);
}

bool fat12_load_all(FileInfo file, char *buffer)
{
    load_entire_entry((Entry *)file.Internal, buffer);

    return true;
}
