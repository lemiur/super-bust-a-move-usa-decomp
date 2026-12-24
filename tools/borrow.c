// borrow.c -- gives an executable without debug info the debug info of another release of the same game
//
//   borrow NAMED PLAIN OUT [-v]                             in the project's folder: it reads config/borrow.csv
//
// NAMED has symbols and debug records, PLAIN has neither. OUT is PLAIN with the symbol table and the .mdebug section of NAMED behind it, in which every
// address is the one that the function, variable or line has in PLAIN. The bytes of PLAIN itself are not changed. All other tools work on OUT.
//
// How an address is found:
// - Functions: the code of both is cut behind each `jr $ra`. Pieces with the same instructions, addresses aside, are the same function; the order is the
//   same in both. Changed functions between two such pieces belong together if both sides have the same number. A call in an unchanged function counts more.
// - Lines and blocks of a changed function: its instructions are aligned with those of the other release.
// - Variables: the same instruction loads the same variable, so each pair of instructions gives a pair of addresses; so do the pointers in tables. What
//   nothing points at lies between two known neighbours. If these moved by different distances, the contents decide.
//   The pointers of a table that changed itself count only where all this fails.
// - config/borrow.csv has what was found by hand: an address in NAMED, the one in PLAIN (0: as found) and the size there (0: the same).
// config/retyped.csv has the structures that differ.
// What stays without an address is dropped and listed (-v).

#include "elf.h"

typedef struct {
    uint32_t addr, size;                                     // size: with the delay slot of the last jump, without padding
    uint64_t hash;
    int mate;                                                // the piece of the other release, or -1
    int same;                                                // the same instructions, addresses aside
    int *to;                                                 // of a changed one: for each instruction, the one it became, or -1
} Piece;

typedef struct {
    uint32_t from, to;
    int votes, how;                                          // how: 1 by an instruction, 2 by a pointer, 3 between neighbours, 4 by its contents, 5 by a pointer in a changed table
} Pair;

static Elf named, plain;
static Piece *a, *b;
static int na, nb, verbose;
static uint32_t plain_gp;
static Pair *pair, *weak;                                    // weak: from tables whose contents changed, used where nothing else helps
static int npair, cap, nweak;

static uint32_t word(const Elf *e, uint32_t addr)
{
    const uint8_t *p = elf_at(e, addr, 4);
    return p ? get32(p) : 0;
}

static int in_image(const Elf *e, uint32_t addr)
{
    return elf_section_at(e, addr) != NULL;
}

static uint32_t reg_info_gp(const Elf *e)
{
    const ElfSection *s = elf_section(e, ".reginfo");
    if (!s || s->size < 24) {
        die("%s has no .reginfo", e->path);
    }
    return get32(e->data + s->offset + 20);
}

// ---------------------------------------------------------------- functions

static uint32_t shape(uint32_t w)                            // an instruction without what can be part of an address
{
    uint32_t op = w >> 26;
    if (op == 2 || op == 3) {
        return op << 26;
    }
    if ((op == 9 || op == 13) && !(w >> 21 & 31)) {          // a plain number: the system calls differ in nothing else
        return w;
    }
    return op == 15 || op == 9 || op == 13 || op == 25 || op == 30 || op == 31 || op >= 32 ? w & 0xFFFF0000 : w;
}

static Piece *cut(const Elf *e, int *n)
{
    const ElfSection *text = elf_section(e, ".text");
    Piece *p = xalloc((text->size / 8 + 1) * sizeof *p);
    uint32_t at = text->addr, end = text->addr + text->size;
    *n = 0;
    while (at < end) {
        uint32_t stop = at;
        while (stop < end && word(e, stop) != 0x03E00008) {
            stop += 4;
        }
        stop = stop + 8 < end ? stop + 8 : end;
        Piece *q = &p[(*n)++];
        *q = (Piece) {at, stop - at, 14695981039346656037ull, -1, 0, NULL};
        for (uint32_t i = at; i < stop; i += 4) {
            q->hash = (q->hash ^ shape(word(e, i))) * 1099511628211ull;
        }
        for (at = stop; at < end && at & 7; at += 4) {
        }
    }
    return p;
}

static void align_pieces(void)
{
    int w = nb + 1;
    uint16_t *len = xalloc((size_t) (na + 1) * (size_t) w * sizeof *len);
    for (int i = na - 1; i >= 0; i--) {
        for (int j = nb - 1; j >= 0; j--) {
            uint16_t x = len[(i + 1) * w + j], y = len[i * w + j + 1];
            len[i * w + j] = a[i].hash == b[j].hash && a[i].size == b[j].size ? (uint16_t) (len[(i + 1) * w + j + 1] + 1) : x > y ? x : y;
        }
    }
    for (int i = 0, j = 0; i < na && j < nb;) {
        if (a[i].hash == b[j].hash && a[i].size == b[j].size) {
            a[i].mate = j;
            b[j].mate = i;
            a[i].same = 1;
            i++;
            j++;
        } else if (len[(i + 1) * w + j] >= len[i * w + j + 1]) {
            i++;
        } else {
            j++;
        }
    }
    free(len);
}

static void align_words(Piece *p, const Piece *q)
{
    int n = (int) p->size / 4, m = (int) q->size / 4, w = m + 1;
    int *len = xalloc((size_t) (n + 1) * (size_t) w * sizeof *len);
    p->to = xalloc((size_t) (n + 1) * sizeof(int));
    for (int i = n - 1; i >= 0; i--) {
        for (int j = m - 1; j >= 0; j--) {
            uint32_t x = word(&named, p->addr + 4 * (uint32_t) i), y = word(&plain, q->addr + 4 * (uint32_t) j);
            int skip = len[(i + 1) * w + j] > len[i * w + j + 1] ? len[(i + 1) * w + j] : len[i * w + j + 1];
            int take = shape(x) == shape(y) ? len[(i + 1) * w + j + 1] + 2 + (x == y) : 0;
            len[i * w + j] = take > skip ? take : skip;
        }
    }
    for (int i = 0, j = 0; i < n; i++) {
        p->to[i] = -1;
        while (j < m && len[i * w + j] == len[i * w + j + 1]) {
            j++;
        }
        if (j < m && len[i * w + j] != len[(i + 1) * w + j]) {
            p->to[i] = j++;
        }
    }
    p->to[n] = m;
    free(len);
}

// ---------------------------------------------------------------- variables

static void vote(uint32_t from, uint32_t to, int votes, int how)
{
    const ElfSection *x = elf_section_at(&named, from), *y = elf_section_at(&plain, to);
    if (!x || !y || strcmp(x->name, y->name)) {
        return;
    }
    if (npair == cap && !(pair = realloc(pair, (size_t) (cap = cap ? 2 * cap : 4096) * sizeof *pair))) {
        die("out of memory");
    }
    pair[npair++] = (Pair) {from, to, votes, how};
}

static int by_pair(const void *x, const void *y)
{
    const Pair *p = x, *q = y;
    return p->from != q->from ? (p->from < q->from ? -1 : 1) : p->to != q->to ? (p->to < q->to ? -1 : 1) : p->how - q->how;
}

static int conflicts;

static void settle(void)                                     // one pair for each address: the one with the most votes
{
    int n = 0;
    qsort(pair, (size_t) npair, sizeof *pair, by_pair);
    for (int i = 0; i < npair;) {
        Pair p = pair[i++];
        while (i < npair && pair[i].from == p.from && pair[i].to == p.to) {
            p.votes += pair[i++].votes;
        }
        if (n && pair[n - 1].from == p.from) {
            conflicts++;
            if (verbose) {
                printf("conflict: 0x%X is 0x%X (%d) or 0x%X (%d)\n", p.from, pair[n - 1].to, pair[n - 1].votes, p.to, p.votes);
            }
            if (p.votes > pair[n - 1].votes) {
                pair[n - 1] = p;
            }
        } else {
            pair[n++] = p;
        }
    }
    npair = n;
}

static const Pair *find_pair(uint32_t from)                  // the last at or before it
{
    int lo = 0, hi = npair;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (pair[mid].from <= from) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo ? &pair[lo - 1] : NULL;
}

// The addresses that a function's instructions form: lui and what is added to it, $gp, jal
static void read_code(const Piece *p, const Piece *q)
{
    uint32_t high[32][2] = {{0}}, gp = named.gp;
    char known[32] = {0};
    for (uint32_t i = 0; i < p->size / 4; i++) {
        int k = p->same ? (int) i : p->to[i];
        uint32_t x = word(&named, p->addr + 4 * i), op = x >> 26, rs = x >> 21 & 31, rt = x >> 16 & 31, rd = x >> 11 & 31;
        uint32_t y = k < 0 ? 0 : word(&plain, q->addr + 4 * (uint32_t) k);
        int32_t lx = (int16_t) x, ly = (int16_t) y;
        int votes = p->same ? 8 : 1, adds = op == 9 || op == 25 || op == 30 || op == 31 || op >= 32;
        if (op == 3 && k >= 0) {
            vote((x & 0x3FFFFFF) << 2, (y & 0x3FFFFFF) << 2, votes, 1);
        }
        if (adds && k >= 0 && rs == 28) {
            vote(gp + (uint32_t) lx, plain_gp + (uint32_t) ly, votes, 1);
        } else if (adds && k >= 0 && known[rs]) {
            vote(high[rs][0] + (uint32_t) lx, high[rs][1] + (uint32_t) ly, votes, 1);
        }
        if (op == 15) {
            known[rt] = k >= 0;
            high[rt][0] = x << 16;
            high[rt][1] = y << 16;
        } else if (op == 0 && ((x & 63) == 33 || (x & 63) == 45) && (known[rs] != known[rt])) {      // addu: an index is added to the upper half
            uint32_t from = known[rs] ? rs : rt;
            high[rd][0] = high[from][0];
            high[rd][1] = high[from][1];
            known[rd] = 1;
        } else if (op == 0) {
            known[rd] = 0;
        } else if (op == 28 || op == 3) {
            known[rd] = 0;
            for (int r = 0; op == 3 && r < 32; r++) {        // a call: only the delay slot may still use one
                known[r] = known[r] && r >= 4 && r <= 11;
            }
        } else if ((op >= 8 && op < 15) || op == 24 || op == 25 || op == 26 || op == 27 || op == 30 || (op >= 32 && op < 40) || op == 55) {
            known[rt] = 0;
        }
    }
}

typedef struct {
    uint32_t from, to, size;
} Hand;

static Hand hand[64];
static int nhand;

static void read_hand(void)
{
    char *text = read_file(hh_path("config/borrow.csv"), NULL), *field[4];
    if (!text) {
        die("there is no config/borrow.csv");
    }
    csv_next(&text, field, 4);
    while (nhand < 64 && csv_next(&text, field, 4) >= 3) {
        hand[nhand++] = (Hand) {(uint32_t) strtoul(field[0], NULL, 16), (uint32_t) strtoul(field[1], NULL, 16), (uint32_t) strtoul(field[2], NULL, 0)};
    }
}

static const Hand *find_hand(uint32_t from)
{
    for (int i = 0; i < nhand; i++) {
        if (hand[i].from == from) {
            return &hand[i];
        }
    }
    return NULL;
}

static int same_contents(uint32_t from, uint32_t to, uint32_t size)      // pointers may differ
{
    const uint8_t *x = elf_at(&named, from, size), *y = elf_at(&plain, to, size);
    if (!x || !y) {
        return 0;
    }
    for (uint32_t i = 0; i < size; i++) {
        if (x[i] != y[i] && !((from + i) - ((from + i) & 3) >= from && (i | 3) < size && in_image(&named, word(&named, (from + i) & ~3u)) && in_image(&plain, word(&plain, (to + i) & ~3u)))) {
            return 0;
        }
    }
    return 1;
}

static const Piece *piece_of(uint32_t addr)
{
    int lo = 0, hi = na;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (a[mid].addr <= addr) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo ? &a[lo - 1] : NULL;
}

// The address in PLAIN, or 0. how: see Pair, 0 for code
static uint32_t translate(uint32_t addr, uint32_t size, int *how)
{
    const ElfSection *s = elf_section_at(&named, addr);
    *how = 0;
    if (!s) {
        return 0;
    }
    if (!strcmp(s->name, ".text")) {
        const Piece *p = piece_of(addr);
        const Pair *v = find_pair(addr);
        if (v && v->from == addr && (p->mate < 0 || v->votes >= 8)) {        // the calls of unchanged functions are certain
            return v->to;
        }
        if (p->mate < 0) {
            return 0;
        }
        uint32_t i = (addr - p->addr) / 4, n = p->size / 4;
        if (p->same || i > n) {
            return b[p->mate].addr + addr - p->addr;
        }
        while (p->to[i] < 0) {
            i++;
        }
        return b[p->mate].addr + 4 * (uint32_t) p->to[i];
    }
    const Hand *by_hand = find_hand(addr);
    if (by_hand && by_hand->to) {
        *how = 6;
        return by_hand->to;
    }
    const Pair *before = find_pair(addr), *after = before ? before + 1 : pair;
    if (before && before->from == addr) {
        *how = before->how;
        return before->to;
    }
    const ElfSection *other = elf_section(&plain, s->name);
    int have[2] = {before && before->from >= s->addr, after < pair + npair && after->from < s->addr + s->size};
    uint32_t to[2] = {have[0] ? before->to + (addr - before->from) : other ? other->addr + (addr - s->addr) : 0,
                      have[1] ? after->to - (after->from - addr) : other ? other->addr + other->size - (s->addr + s->size - addr) : 0};
    if (to[0] == to[1]) {
        *how = 3;
        return to[0];
    }
    for (int i = 0; size && i < 2; i++) {
        if (to[i] && same_contents(addr, to[i], size)) {
            *how = 4;
            return to[i];
        }
    }
    for (int i = 0; i < nweak; i++) {
        if (weak[i].from == addr) {
            *how = 5;
            return weak[i].to;
        }
    }
    return 0;
}

static void read_tables(void)                                // the pointers in variables whose place is known
{
    int n = npair;
    for (int i = 0; i < named.nsymbols; i++) {
        const ElfSymbol *s = &named.symbols[i];
        const ElfSection *in = s->section ? elf_section_at(&named, s->addr) : NULL;
        int how;
        uint32_t to = in && in->type != 8 && strcmp(in->name, ".text") && s->size >= 4 && !(s->addr & 3) ? translate(s->addr, s->size, &how) : 0;
        int same = to && same_contents(s->addr, to, s->size);
        if (!same && !(to && how == 1)) {
            continue;
        }
        for (uint32_t k = 0; k + 4 <= s->size; k += 4) {
            uint32_t x = word(&named, s->addr + k), y = word(&plain, to + k);
            const Pair *v = x != y && in_image(&named, x) && in_image(&plain, y) ? find_pair(x) : NULL;
            if (v && v->from != x && same) {
                vote(x, y, 1, 2);
            } else if (v && v->from != x) {
                weak = realloc(weak, (size_t) (nweak + 1) * sizeof *weak);
                weak[nweak++] = (Pair) {x, y, 1, 5};
            }
        }
    }
    settle();
}

// ---------------------------------------------------------------- the new file

typedef struct {
    uint8_t *d;
    size_t n, cap;
} Out;

static void put(Out *o, const void *p, size_t n)
{
    if (o->n + n > o->cap && !(o->d = realloc(o->d, o->cap = 2 * (o->n + n)))) {
        die("out of memory");
    }
    memcpy(o->d + o->n, p, n);
    o->n += n;
}

static void set32(uint8_t *p, uint32_t v)
{
    memcpy(p, &v, 4);
}

static int count[7], lost, alone;

// A variable without contents, which a single instruction names and no neighbour confirms
static int rests_on_one(uint32_t addr, uint32_t size)
{
    const Pair *v = find_pair(addr);
    uint32_t moved = v->to - addr;
    return v->votes <= 8 && !elf_at(&named, addr, size ? size : 1) && !(v > pair && v[-1].to - v[-1].from == moved) && !(v + 1 < pair + npair && v[1].to - v[1].from == moved);
}

static void drop(const char *what, const char *name, uint32_t addr)
{
    lost++;
    if (verbose) {
        printf("no place: %s %s 0x%X\n", what, name, addr);
    }
}

// config/retyped.csv: structures that have a member less in PLAIN. Its text is cut out of the type's record
static void retype(char *record)
{
    static struct {
        char *type, *without;
        int size;
    } change[16];
    static int n = -1;
    char *text = n < 0 ? read_file(hh_path("config/retyped.csv"), NULL) : NULL, *field[4];
    if (n < 0) {
        n = 0;
        while (text && n < 16 && csv_next(&text, field, 4) >= 3) {
            change[n].type = field[0];
            change[n].without = field[1];
            change[n++].size = atoi(field[2]);
        }
    }
    for (int i = 0; i < n; i++) {
        size_t len = strlen(change[i].type);
        char *s = strncmp(record, change[i].type, len) || record[len] != ':' ? NULL : strstr(record, "=s"), want[100], size[12];
        snprintf(want, sizeof want, "%s:", change[i].without);
        char *member = s ? strstr(s, want) : NULL, *end = member ? strchr(member, ';') : NULL;
        size_t digits = s ? strspn(s + 2, "0123456789") : 0;
        if (!end || (size_t) snprintf(size, sizeof size, "%d", change[i].size) != digits) {
            continue;
        }
        memcpy(s + 2, size, digits);
        memmove(member, end + 1, strlen(end + 1) + 1);
    }
}

static void move_debug(uint8_t *m, uint32_t shift)           // the .mdebug section: its offsets count from the start of the file
{
    uint32_t base = elf_section(&named, ".mdebug")->offset;
    uint32_t syms = get32(m + 36) - base, strs = get32(m + 60) - base, nfd = get32(m + 72), fds = get32(m + 76) - base;
    int how;
    for (uint32_t i = 0; i < nfd; i++) {
        uint8_t *fd = m + fds + 72 * i;
        uint32_t adr = get32(fd), to = adr ? translate(adr, 0, &how) : 0;
        const char *text = (const char *) m + strs + get32(fd + 8);
        for (uint32_t j = 0, n = get32(fd + 20); j < n; j++) {
            uint8_t *s = m + syms + 12 * (get32(fd + 16) + j);
            uint32_t iss = get32(s), value = get32(s + 4), bits = get32(s + 8), index = bits >> 12, code = index & 0xFF, t;
            const char *name = iss == 0xFFFFFFFF ? "" : text + iss;
            if ((index & 0xFFF00) == 0x8F300 && code == 0x80) {
                retype((char *) name);
            }
            if ((index & 0xFFF00) != 0x8F300) {
                t = (bits & 63) == 5 || (bits & 63) == 6 || (bits & 63) == 14 ? translate(value, 0, &how) : 0;
                if (t) {
                    set32(s + 4, t);
                }
            } else if (code == 0xC0 || code == 0xE0) {       // a block: its address counts from the file's
                t = translate(value + adr, 0, &how);
                set32(s + 4, t ? t - to : 0);
            } else if (code == 0x24 || code == 0x26 || code == 0x28 || code == 0x44 || code == 0x64 || code == 0x84) {
                if (value && in_image(&named, value)) {
                    const char *colon = strchr(name, ':');
                    uint32_t size = 0;
                    const ElfSymbol *sym = colon ? elf_symbol_at(&named, value) : NULL;
                    size = sym && sym->addr == value ? sym->size : 0;
                    if (!(t = translate(value, size, &how)) && colon) {
                        drop("record", name[0] ? strndup(name, (size_t) (colon - name)) : "", value);
                    }
                    set32(s + 4, t);
                }
            }
        }
        set32(fd, to);
    }
    for (int at = 12; at <= 92; at += 8) {
        if (get32(m + at)) {
            set32(m + at, get32(m + at) + shift);
        }
    }
}

static int section_index(const Elf *e, uint32_t addr)
{
    const ElfSection *s = elf_section_at(e, addr);
    return s ? (int) (s - e->sections) : 0xFFF1;
}

static void write_out(const char *path)
{
    const ElfSection *debug = elf_section(&named, ".mdebug"), *symtab = elf_section(&named, ".symtab"), *strtab = &named.sections[symtab->link];
    Out o = {0};
    static const uint8_t zero[16];
    put(&o, plain.data, plain.size);
    put(&o, zero, (16 - o.n % 16) % 16);

    uint32_t at[4];
    uint8_t *m = xalloc(debug->size);
    memcpy(m, named.data + debug->offset, debug->size);
    at[0] = (uint32_t) o.n;
    move_debug(m, at[0] - debug->offset);
    put(&o, m, debug->size);
    put(&o, zero, (16 - o.n % 16) % 16);

    at[1] = (uint32_t) o.n;
    for (int i = 0; i < named.nsymbols; i++) {
        const ElfSymbol *s = &named.symbols[i];
        uint8_t sym[16];
        memcpy(sym, named.data + symtab->offset + 16 * i, 16);
        if (!strcmp(s->name, "_gp")) {
            set32(sym + 4, plain_gp);
        } else if (s->section && s->section < 0xFF00 && in_image(&named, s->addr)) {
            int how;
            uint32_t to = translate(s->addr, s->size, &how);
            const Piece *p = to && s->type == ELF_FUNC ? piece_of(s->addr) : NULL;
            if (!to) {
                if (s->type == ELF_FUNC || s->type == ELF_OBJECT) {
                    drop(s->type == ELF_FUNC ? "function" : "variable", s->name, s->addr);
                }
                memset(sym, 0, 16);
            } else {
                count[how] += s->type == ELF_FUNC || s->type == ELF_OBJECT;
                if (s->type == ELF_OBJECT && how == 1 && rests_on_one(s->addr, s->size)) {
                    alone++;
                    if (verbose) {
                        printf("one use only: %s 0x%X, now 0x%X\n", s->name, s->addr, to);
                    }
                }
                set32(sym + 4, to);
                if (p && p->mate >= 0 && !p->same && p->addr == s->addr) {
                    set32(sym + 8, b[p->mate].size);
                }
                if (find_hand(s->addr) && find_hand(s->addr)->size) {
                    set32(sym + 8, find_hand(s->addr)->size);
                }
                int k = section_index(&plain, to);
                sym[14] = (uint8_t) k;
                sym[15] = (uint8_t) (k >> 8);
            }
        }
        put(&o, sym, 16);
    }
    at[2] = (uint32_t) o.n;
    put(&o, named.data + strtab->offset, strtab->size);
    put(&o, zero, (16 - o.n % 16) % 16);

    uint32_t head = get32(plain.data + 32), strx = get16(plain.data + 50), n = (uint32_t) plain.nsections;
    const ElfSection *names = &plain.sections[strx];
    static const char added[] = ".mdebug\0.symtab\0.strtab";
    at[3] = (uint32_t) o.n;
    put(&o, plain.data + names->offset, names->size);
    put(&o, added, sizeof added);
    put(&o, zero, (16 - o.n % 16) % 16);
    uint32_t table = (uint32_t) o.n;
    for (uint32_t i = 0; i < n; i++) {
        uint8_t h[40];
        memcpy(h, plain.data + head + 40 * i, 40);
        if (i == strx) {
            set32(h + 16, at[3]);
            set32(h + 20, names->size + (uint32_t) sizeof added);
        }
        put(&o, h, 40);
    }
    uint32_t more[3][10] = {
        {names->size, debug->type, 0, 0, at[0], debug->size, 0, 0, 4, 0},
        {names->size + 8, 2, 0, 0, at[1], symtab->size, n + 2, symtab->info, 4, 16},
        {names->size + 16, 3, 0, 0, at[2], strtab->size, 0, 0, 1, 0},
    };
    put(&o, more, sizeof more);
    set32(o.d + 32, table);
    o.d[48] = (uint8_t) (n + 3);
    o.d[49] = (uint8_t) ((n + 3) >> 8);

    FILE *f = fopen(path, "wb");
    if (!f || fwrite(o.d, 1, o.n, f) != o.n || fclose(f)) {
        die("can't write %s", path);
    }
}

int main(int argc, char **argv)
{
    verbose = argc == 5 && !strcmp(argv[4], "-v");
    if (argc != 4 + verbose) {
        die("borrow NAMED PLAIN OUT [-v]");
    }
    if (!elf_open(&named, argv[1]) || !elf_open(&plain, argv[2])) {
        die("%s", elf_error);
    }
    if (!elf_section(&named, ".mdebug") || !elf_section(&named, ".symtab")) {
        die("%s has no debug info", argv[1]);
    }
    read_hand();
    plain_gp = reg_info_gp(&plain);
    a = cut(&named, &na);
    b = cut(&plain, &nb);
    align_pieces();
    int same = 0, changed = 0, apart = 0;
    for (int i = 0; i < na;) {
        int n = 0, first = i ? a[i - 1].mate + 1 : 0, m = 0;
        while (i + n < na && a[i + n].mate < 0) {
            n++;
        }
        while (first + m < nb && b[first + m].mate < 0) {
            m++;
        }
        for (int k = 0; n == m && k < n; k++) {
            a[i + k].mate = first + k;
            b[first + k].mate = i + k;
            align_words(&a[i + k], &b[first + k]);
            changed++;
            if (verbose) {
                const ElfSymbol *s = elf_symbol_at(&named, a[i + k].addr);
                printf("changed: %s 0x%X, %u bytes, now 0x%X, %u\n", s ? s->name : "?", a[i + k].addr, a[i + k].size, b[first + k].addr, b[first + k].size);
            }
        }
        apart += n == m ? 0 : n;
        if (n && n != m && verbose) {
            const ElfSymbol *s = elf_symbol_at(&named, a[i].addr);
            printf("%d functions from %s 0x%X on have %d in their place\n", n, s ? s->name : "?", a[i].addr, m);
        }
        i += n;
        same += i < na;
        i += i < na;
    }
    for (int i = 0; i < na; i++) {
        if (a[i].mate >= 0) {
            read_code(&a[i], &b[a[i].mate]);
        }
    }
    settle();
    for (int pass = 0; pass < 4; pass++) {
        read_tables();
    }
    write_out(argv[3]);
    printf("functions: %d the same, %d changed, %d without a partner\n", same, changed, apart);
    printf("symbols with a place: %d code, %d by an instruction, %d by a pointer, %d between neighbours, %d by their contents, %d by a changed table, %d by hand; %d dropped; %d conflicts\n",
           count[0], count[1], count[2], count[3], count[4], count[5], count[6], lost, conflicts);
    printf("variables that rest on one instruction, without contents or a neighbour to confirm them: %d\n", alone);
    return 0;
}
