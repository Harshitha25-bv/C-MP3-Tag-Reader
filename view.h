#ifndef VIEW_H
#define VIEW_H

#include "types.h"

int read_and_validate_view(char *filename, ViewInfo *v);
int open_file_view(ViewInfo *v);
int check_ID3_tag(ViewInfo *v);
int read_frame(ViewInfo *v);
int view(char *filename);

#endif