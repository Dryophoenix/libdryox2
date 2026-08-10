#include "libdryox/dryo_make.h"

int main(void) {
	dryo_make_dirs("testing/a/b/c");
	dryo_make_file("testing/a/b/c/test.log");
	dryo_make_file_rec("testing/d/e/f/test.log");
}
