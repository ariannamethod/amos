/* Host check of the board's life slots (amos3/firmware/main/life.h).
 *   cc -O1 -o life_test life_test.c -lm && ./life_test "$(mktemp -d)" */
#define AMOS_NO_MAIN
#include "../../amos.c"
#include "../firmware/main/life.h"
#include <unistd.h>

static int fails;
#define CHECK(c) do { if (c) printf("ok   %s\n", #c); else { printf("FAIL %s\n", #c); ++fails; } } while (0)

int main(int argc, char **argv)
{
    static Snapshot s, w;
    char a[128], b[128];
    long size;
    FILE *f;
    int next = 0, rejected = 0;
    const char *dir = argc > 1 ? argv[1] : ".";
    snprintf(a, sizeof a, "%s/A", dir);
    snprintf(b, sizeof b, "%s/B", dir);

    CHECK(!life_load(&w, dir, &next, &rejected) && rejected == 0);
    snapshot_init(&s, 7, AMOS_NORMAL);
    s.subject.glyph.enabled = GLYPH_EVENTS;
    s.world.tick = 10; CHECK(life_save(&s, dir, &next) && next == 1);
    s.world.tick = 20; CHECK(life_save(&s, dir, &next) && next == 0);
    CHECK(life_load(&w, dir, &next, &rejected) && w.world.tick == 20 && w.seed == 7 && next == 0 && rejected == 0);
    s.world.tick = 30; CHECK(life_save(&s, dir, &next) && next == 1);
    CHECK(life_load(&w, dir, &next, &rejected) && w.world.tick == 30 && next == 1);

    /* A cut in the middle of writing A: the newest slot is torn in half. */
    f = fopen(a, "rb"); fseek(f, 0, SEEK_END); size = ftell(f); fclose(f);
    CHECK(truncate(a, size / 2) == 0);
    CHECK(life_load(&w, dir, &next, &rejected) && w.world.tick == 20 && rejected == 1 && next == 0);
    s.world.tick = 40; CHECK(life_save(&s, dir, &next) && next == 1);
    CHECK(life_load(&w, dir, &next, &rejected) && w.world.tick == 40 && rejected == 0);

    /* Both slots torn: nothing to wake, both reported. */
    CHECK(truncate(a, size / 2) == 0 && truncate(b, size / 2) == 0);
    CHECK(!life_load(&w, dir, &next, &rejected) && rejected == 2);

    remove(a); remove(b);
    CHECK(!life_load(&w, dir, &next, &rejected) && rejected == 0);
    printf("%s\n", fails ? "FAIL" : "ALL PASS");
    return fails != 0;
}
