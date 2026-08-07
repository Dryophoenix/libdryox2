#ifndef DRYO_MAKE_H
#define DRYO_MAKE_H

// With all of these functions,
// give them their absolute filepath/dirpath,
// or be very careful.
//
// Know where they're going to make their files.

// Recursively makes dirpath with mode 0777.
//
// If you want to pass a filepath, use
// dryo_make_file_rec() instead.

int dryo_make_dirs(const char *dirpath);

// Opens and closes a file with mode O_CREAT and mode 0666.
//
// If the path/to/file doesn't already exist, use
// dryo_make_file_rec() instead.

int dryo_make_file(const char *filepath);

// Recursively makes path/to/file with mode 0777,
// and then
// opens and closes a file with mode O_CREAT and mode 0666.

int dryo_make_file_rec(const char *filepath);

#endif
