#ifndef SHALIMAR_VERSION_H
#define SHALIMAR_VERSION_H

/* Shalimar's number, once. The compiler answers it to --version and prints it in its banner (src/Driver.cpp), and
   the runtime carries it in a string of its own (Runtime.cpp): a program compiled by one shalimar links the runtime
   built with it, so the two are one release and share one number. */
/* 1.4 (2026-12-15, Fable 5.2's review of the three compilers): the driver links a C6747 program with GRIDE's lnk6x and
   RTS6x beside it, as c90 and cpp11 do, unless SHALIMAR_TI or SHALIMAR_TILIB names TI's; its usage says shalimar,
   .shl and "the Shalimar language compiler", as --version does. The runtime is unchanged and numbered with it. */
/* 1.6 (2026-12-16): GRIDE's 1.4, above, brought onto this repository's 1.5 - GRIDE numbers it 1.4, so it is 1.6 here. */
#define SHALIMAR_VERSION "1.6"

#endif
