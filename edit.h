#ifndef EDIT_H
#define EDIT_H

#include "types.h"

int read_and_validate_edit(char *filename, char *option, char *value, EditInfo *e);
int open_files_edit(EditInfo *e);
int check_ID3_tag_edit(EditInfo *e);
int read_tag_size_edit(EditInfo *e);
int get_frame_id(EditInfo *e);
int copy_header(EditInfo *e);
int process_frame(EditInfo *e, unsigned int remaining);
int process_all_frames(EditInfo *e);
int copy_remaining_data(EditInfo *e);
int update_tag_size(EditInfo *e);
int replace_original_file(EditInfo *e);
int edit(char *filename, char *option, char *value);

#endif
