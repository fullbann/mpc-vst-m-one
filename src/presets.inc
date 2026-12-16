// ---------------------------------------------------------------- MPC preset files (1.3.4, Fullban 16 Dec 2026)
// M-One writes its own MPC preset files (Presets/NNNNN-Category-Maker-Name.xpl in the plugin folder) from the sounds the
// user has: the factory programs and combinations from their ROMs, and every program and combination of every bank in
// Content/Banks. The MPC lists them in its PRESET menu sorted into categories (the same as the Browse page's tabs) and
// loads them through the plugin's own state ("M1S1;..."). Nothing from the ROMs is shipped: the files are made on the
// user's own MPC. It runs once in the background when a new set of sounds is found (Presets/.mone-stamp), at low
// priority; the MPC lists the new files after its next restart. Files M-One did not make are left alone.
namespace presets {
const char* const kCat[18] = {"Piano", "Keys", "Organ", "Bass", "Guitar", "Pad", "Strings", "Brass", "Wind", "World",
                              "Mallet", "Bell", "Rhythm", "SFX", "Lead", "Drums", "Other", "Combi"};
const uint8_t kMsCat[100] = {0,1,1,1,1,2,2,2,4,4,4,9,9,3,3,3,3,3,3,10,11,11,11,9,9,10,8,8,8,5,5,6,7,7,8,7,7,7,8,9,9,12,13,13,13,
                             11,10,10,10,10,12,13,13,13,13,13,4,4,10,10,13,13,13,4,4,4,3,3,3,13,14,14,5,5,5,5,5,1,1,1,0,1,10,3,
                             3,11,2,2,5,14,14,14,14,14,14,14,14,14,14,14};
int cat_of(const uint8_t* r) { return r[10] == 2 ? 15 : r[12] < 100 ? kMsCat[r[12]] : 16; }
uint64_t h64(const uint8_t* r, int n) { uint64_t h = 1469598103934665603ull; for (int i = 0; i < n; ++i) h = (h ^ r[i]) * 1099511628211ull; return h; }
// the name as a file name part: no - / \ : * ? " < > |, single spaces
void clean(const char* in, char* out, int n) {
    int o = 0; bool sp = true;
    for (const char* p = in; *p && o < n - 1; ++p) {
        char c = *p; if (strchr("-/\\:*?\"<>|", c) || c < 32 || c > 126) c = ' ';
        if (c == ' ') { if (sp) continue; sp = true; } else sp = false;
        out[o++] = c;
    }
    while (o > 0 && (out[o - 1] == ' ' || out[o - 1] == '.')) --o;
    out[o] = 0;
}
bool junk(const uint8_t* r, const char* nm) {   // empty slots and unreadable names
    int odd = 0; for (int i = 0; i < 10; ++i) if (r[i] && (r[i] < 32 || r[i] > 126)) ++odd;
    return odd >= 3 || !nm[0] || !strncasecmp(nm, "INIT", 4);
}
void esc(const char* v, std::string& o) {
    for (const unsigned char* p = (const unsigned char*)v; *p; ++p) {
        if ((isalnum(*p) && *p < 128) || *p == '.' || *p == '_' || *p == '-') o += (char)*p;
        else { char b[4]; snprintf(b, sizeof b, "%%%02X", *p); o += b; }
    }
}
std::string xml(const char* s) {
    std::string o; for (const char* p = s; *p; ++p) { if (*p == '&') o += "&amp;"; else if (*p == '<') o += "&lt;"; else if (*p == '>') o += "&gt;"; else if (*p == '"') o += "&quot;"; else o += *p; }
    return o;
}
// JUCE MemoryBlock::toBase64Encoding
std::string b64(const std::vector<uint8_t>& b) {
    static const char T[] = ".ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string o = std::to_string(b.size()) + ".";
    const size_t bits = b.size() * 8;
    for (size_t s = 0; s < bits; s += 6) {
        size_t byte = s >> 3; int off = (int)(s & 7), res = 0, sofar = 0, nb = 6;
        while (nb > 0 && byte < b.size()) { int t = nb < 8 - off ? nb : 8 - off; res |= ((b[byte] & ((0xff >> (8 - t)) << off)) >> off) << sofar; sofar += t; nb -= t; ++byte; off = 0; }
        o += T[res];
    }
    return o;
}
void be32(std::vector<uint8_t>& v, uint32_t x) { v.push_back(x >> 24); v.push_back(x >> 16); v.push_back(x >> 8); v.push_back(x); }
bool write_xpl(const char* path, const char* so, const char* preset, const std::string& st) {
    std::vector<uint8_t> c; const char* hd = "CcnK"; c.insert(c.end(), hd, hd + 4); be32(c, 0);
    const char* fb = "FBCh"; c.insert(c.end(), fb, fb + 4); be32(c, 1); be32(c, 0x46624d31u); be32(c, 1303); be32(c, 1);
    c.insert(c.end(), 128, 0); be32(c, (uint32_t)st.size() + 1); c.insert(c.end(), st.begin(), st.end()); c.push_back(0);
    std::string x = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n\n<pluginstate>\n  <version file=\"1\" date=\"2026-12-16-00-00\"/>\n"
        "  <PLUGIN name=\"M-One\" descriptiveName=\"M-One\" format=\"VST\" category=\"Synth\" manufacturer=\"Fullban\"\n"
        "          version=\"1.0\" file=\"" + xml(so) + "\" uid=\"46624d31\" isInstrument=\"1\" fileTime=\"0\"\n"
        "          infoUpdateTime=\"0\" numInputs=\"0\" numOutputs=\"2\" isShell=\"0\"/>\n"
        "  <preset>" + xml(preset) + "</preset>\n  <state>" + b64(c) + "</state>\n</pluginstate>\n";
    FILE* f = fopen(path, "wb"); if (!f) return false;
    bool ok = fwrite(x.data(), 1, x.size(), f) == x.size(); ok = (fclose(f) == 0) && ok; return ok;
}
struct Item { int cat; std::string maker, name, state; };
void* build(void*) {
    nice(15);
    Dl_info di; if (!dladdr((void*)&lib_anchor, &di) || !di.dli_fname || di.dli_fname[0] != '/') return nullptr;
    char dir[600]; snprintf(dir, sizeof dir, "%s", di.dli_fname); bool found = false;
    for (int up = 0; up < 3 && !found; ++up) { char* sl = strrchr(dir, '/'); if (!sl) break; *sl = 0; char t[700]; snprintf(t, sizeof t, "%s/plugin.json", dir); found = access(t, F_OK) == 0; }
    if (!found) return nullptr;
    rom_init(); lib_init();
    // what we have: the .so's path, the ROMs, every bank file (name, size, time) - any change makes a new set
    std::string sig = std::string("v1|") + di.dli_fname + (g_rom ? "|rom" : "|norom");
    for (int i = 0; i < g_nBank; ++i) { struct stat s; if (!stat(g_bank[i].path, &s)) { char b[96]; snprintf(b, sizeof b, "|%lld:%lld", (long long)s.st_size, (long long)s.st_mtime); sig += g_bank[i].path; sig += b; } }
    char pd[700], stamp[760]; snprintf(pd, sizeof pd, "%s/Presets", dir); snprintf(stamp, sizeof stamp, "%s/.mone-stamp", pd);
    { char hb[32]; snprintf(hb, sizeof hb, "%016llx", (unsigned long long)h64((const uint8_t*)sig.data(), (int)sig.size()));
      FILE* f = fopen(stamp, "r"); char old[32] = ""; if (f) { if (!fgets(old, sizeof old, f)) old[0] = 0; fclose(f); }
      if (!strncmp(old, hb, 16)) return nullptr; sig = hb; }
    std::vector<Item> it; std::vector<uint64_t> seen; char nm[16], cn[64];
    auto add_prog = [&](const uint8_t* r, int i, const char* maker, const char* an, const char* bn) {
        name_of(r, nm); if (r[10] > 2 || junk(r, nm)) return;
        uint64_t h = h64(r, m1::kProgLen); for (uint64_t s : seen) if (s == h) return; seen.push_back(h);
        Item x; x.cat = cat_of(r); x.maker = maker; clean(nm, cn, sizeof cn); x.name = cn;
        char b[64]; snprintf(b, sizeof b, "M1S1;m=0;p=%d;s=%d", i, an ? 1 : 0); x.state = b;
        if (an) { x.state += ";an="; esc(an, x.state); x.state += ";bn="; esc(bn, x.state); }
        it.push_back(x); };
    auto add_combi = [&](const uint8_t* r, int i, const char* maker, const char* an, const char* bn) {
        name_of(r, nm); if (junk(r, nm)) return;
        Item x; x.cat = 17; x.maker = maker; clean(nm, cn, sizeof cn); x.name = cn;
        char b[64]; snprintf(b, sizeof b, "M1S1;m=1;c=%d;s=%d", i, an ? 1 : 0); x.state = b;
        if (an) { x.state += ";an="; esc(an, x.state); x.state += ";bn="; esc(bn, x.state); }
        it.push_back(x); };
    if (g_rom) {
        for (int i = 0; i < m1::kPrograms; ++i) add_prog(g_rom->programs + i * m1::kProgLen, i, "Factory", nullptr, nullptr);
        for (int i = 0; i < m1::kPrograms; ++i) add_combi(g_rom->combis + i * m1::kCombiLen, i, "Factory", nullptr, nullptr);
    }
    std::vector<uint8_t> d(8 + 100 * m1::kProgLen + 100 * m1::kCombiLen);
    for (int a = 0; a < g_nAuth; ++a) for (int k = 0; k < g_auth[a].count; ++k) {
        const LibBank& B = g_bank[g_auth[a].first + k]; FILE* f = fopen(B.path, "rb"); if (!f) continue;
        size_t n = fread(d.data(), 1, d.size(), f); fclose(f);
        if (n < 8 + 100 * (size_t)m1::kProgLen || memcmp(d.data(), "M1B1", 4)) continue;
        char maker[64]; clean(g_auth[a].name, maker, sizeof maker); if (!maker[0]) snprintf(maker, sizeof maker, "Bank");
        for (int i = 0; i < 100; ++i) add_prog(d.data() + 8 + i * m1::kProgLen, i, maker, g_auth[a].name, B.name);
        if ((d[4] & 1) && n >= d.size()) for (int i = 0; i < 100; ++i) add_combi(d.data() + 8 + 100 * m1::kProgLen + i * m1::kCombiLen, i, maker, g_auth[a].name, B.name);
    }
    std::stable_sort(it.begin(), it.end(), [](const Item& x, const Item& y) { return x.cat < y.cat; });
    mkdir(pd, 0755);
    if (DIR* od = opendir(pd)) {   // our own earlier files only: "NNNNN-" (five digits)
        while (dirent* e = readdir(od)) { const char* s = e->d_name; size_t l = strlen(s);
            if (l > 10 && isdigit(s[0]) && isdigit(s[1]) && isdigit(s[2]) && isdigit(s[3]) && isdigit(s[4]) && s[5] == '-' && !strcasecmp(s + l - 4, ".xpl")) { char p[1000]; snprintf(p, sizeof p, "%s/%s", pd, s); remove(p); } }
        closedir(od); }
    int made = 0;
    for (size_t i = 0; i < it.size() && i < 99999; ++i) {
        const Item& x = it[i]; char p[1200];
        snprintf(p, sizeof p, "%s/%05d-%s-%s-%s.xpl", pd, (int)i, kCat[x.cat], x.maker.c_str(), x.name.c_str());
        if (write_xpl(p, di.dli_fname, x.name.c_str(), x.state)) ++made;
    }
    if (FILE* f = fopen(stamp, "w")) { fprintf(f, "%s\n%d presets\n", sig.c_str(), made); fclose(f); }
    fprintf(stderr, "M-One: %d MPC preset files made in %s (restart the MPC to list them)\n", made, pd);
    return nullptr;
}
pthread_once_t once = PTHREAD_ONCE_INIT;
void start_once() { pthread_t t; pthread_attr_t a; pthread_attr_init(&a); pthread_attr_setdetachstate(&a, PTHREAD_CREATE_DETACHED);
    if (pthread_create(&t, &a, build, nullptr) != 0) build(nullptr); pthread_attr_destroy(&a); }
void start() { if (!getenv("MONE_NO_PRESETS")) pthread_once(&once, start_once); }
}   // namespace presets
