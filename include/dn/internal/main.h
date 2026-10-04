#pragma once

// == MAIN ENTRY INTERNAL =================================================== //

typedef enum DnExitCode DnExitCode;

DnExitCode DnMainWrapper(int argc, char* argv[]);
DnExitCode DnMain();
