#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include "../6502.h"

#define __fastcall
#define wsprintf(buf, ...) std::snprintf(buf, sizeof(buf), __VA_ARGS__)
struct TObject {};
struct Display {
    int lines = 0;
    void TextOut(int, int, const char *) { ++lines; }
};
struct TMainForm {
    Display display;
    Display *Canvas = &display;
    void FormCreate(TObject *);
    void Timer1Timer(TObject *);
};

#include "../build/methods.inc"

// Record the C++ frame scheduler's calls in place of executing x86 assembly.
unsigned lines, interrupts;
void Exec6502() {
    assert(ScanLine == lines);
    assert((CPUmemory[0x2002] & 0x80) == (lines < 243 ? 0 : 0x80));
    ++lines;
}
void DoNMI6502() {
    assert(ScanLine == 243 && lines == 243);
    ++interrupts;
}

using Bytes = std::vector<unsigned char>;
bool load(const Bytes &image) {
    FILE *file = std::tmpfile();
    assert(file);
    assert(std::fwrite(image.data(), 1, image.size(), file) == image.size());
    std::rewind(file);
    bool ok = LoadImage(file);
    std::fclose(file);
    return ok;
}

void testMapper() {
    Bytes image(16 + 16384);
    std::memcpy(image.data(), "NES\x1A", 4);
    image[4] = 1;
    image[16] = 0x2a;
    image[16 + 0x3ffc] = 0x34;
    image[16 + 0x3ffd] = 0x81;
    PPUmemory[0] = 5;
    assert(load(image));
    assert(ROMloaded && PC == 0x8134 && !CHRcount && !PPUmemory[0]);
    assert(CPUmemory[0x8000] == 0x2a && CPUmemory[0xc000] == 0x2a);

    // Two 16 KiB banks, a trainer before PRG and a separate CHR bank.
    const int start = 16 + 512;
    Bytes wide(start + 32768 + 8192);
    std::memcpy(wide.data(), "NES\x1A", 4);
    wide[4] = 2;
    wide[5] = 1;
    wide[6] = 5;
    wide[start] = 0x37;
    wide[start + 16384] = 0x47;
    wide[start + 0x7ffd] = 0xc0;
    wide[start + 32768] = 0x57;
    assert(load(wide));
    assert(Mirroring && PC == 0xc000 && PRGcount == 2 && CHRcount == 1);
    assert(CPUmemory[0x8000] == 0x37 && CPUmemory[0xc000] == 0x47 && PPUmemory[0] == 0x57);

    char *previous = PRGpointer;
    wide.pop_back();
    assert(!load(wide));
    image[6] = 0x10;
    assert(!load(image));
    image[6] = 0;
    image[4] = 0;
    assert(!load(image));
    image[4] = 1;
    image[0] = 0;
    assert(!load(image));
    assert(!load(Bytes(15)));
    assert(PRGpointer == previous && PC == 0xc000 && PPUmemory[0] == 0x57);
    std::free(PRGpointer);
    std::free(CHRpointer);
    PRGpointer = CHRpointer = nullptr;
}

int main() {
    testMapper();
    TMainForm form;
    form.FormCreate(nullptr);
    const unsigned char row[] = {1, 2, 0, 3, 0, 0, 0, 0};
    assert(std::memcmp(TilePatterns + 0x5090 * 8, row, 8) == 0);
    for (int enabled = 0; enabled < 2; ++enabled) {
        lines = interrupts = 0;
        CPUmemory[0x2000] = enabled ? 0x80 : 0;
        form.Timer1Timer(nullptr);
        assert(lines == 262 && interrupts == static_cast<unsigned>(enabled));
    }
    assert(form.display.lines == 4);
}
