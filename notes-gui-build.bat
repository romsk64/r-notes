REM пока нету make/cmake

REM set CCOMP=gcc

set RESFILE=notes-gui.rc
set RESFILEIMM=obj-notes-gui.res
set SRCFILE=notes-gui.c
set OUTFILE=notes-gui.exe
set LIB_DIR=libui-ng\build
set INCL_DIR=libui-ng

windres %RESFILE% -O coff -o %RESFILEIMM%
gcc %SRCFILE% %RESFILEIMM% -Wall -Wextra -L%LIB_DIR% -I%INCL_DIR% -lui -o %OUTFILE%
