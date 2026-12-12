
#ifndef RELASI_H
#define RELASI_H

struct Potensi;

struct Relasi {
    Potensi *child;
    Relasi *next;
};

#endif

