#define NOB_IMPLEMENTATION
#include "nob.h"

int main(int argc, char **argv)
{
    // 컴파일
    NOB_GO_REBUILD_URSELF(argc, argv);
    if (!nob_mkdir_if_not_exists("build/")) {
        return 1;
    }

    Nob_Cmd cmd = {0};

    int rebuild = nob_needs_rebuild1("build/generator.exe", "generator.c");
    if (rebuild < 0) return 1;
    if (rebuild) {
        nob_cmd_append(&cmd, "gcc", "-Wall", "-Wextra", "-o", "build/generator.exe", "generator.c");
        if (!nob_cmd_run(&cmd)) return 1;
    }

    nob_cmd_append(&cmd, "build/generator.exe");
    if (!nob_cmd_run(&cmd)) return 1;

    return 0;
}
