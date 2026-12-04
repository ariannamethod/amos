/* The life on flash. Included after amos.c. Two slots, A and B, are written in
 * turn through amos.c's snapshot_save (temporary file, rename, hash). A power
 * cut during a save leaves the other slot whole; on waking, the valid slot
 * with the later tick wins and a slot that fails its hash or validation is
 * counted as rejected. */
#include <stdio.h>
#include <stdlib.h>

static int life_exists(const char *path)
{
    FILE *f = fopen(path, "rb");
    if (f) fclose(f);
    return f != NULL;
}

/* Returns 1 when a slot holds a life; *next is the slot to overwrite next. */
static int life_load(Snapshot *s, const char *dir, int *next, int *rejected)
{
    char a[256], b[256];
    Snapshot *other;
    int ok_a, ok_b;
    *next = 0;
    *rejected = 0;
    if (snprintf(a, sizeof a, "%s/A", dir) >= (int)sizeof a) return 0; /* a cut path would name the directory */
    snprintf(b, sizeof b, "%s/B", dir);
    if (!(other = (Snapshot *)malloc(sizeof *other))) return 0;
    ok_a = snapshot_load(s, a);
    ok_b = snapshot_load(other, b);
    *rejected = (!ok_a && life_exists(a)) + (!ok_b && life_exists(b));
    if (ok_b && (!ok_a || other->world.tick > s->world.tick)) *s = *other;
    else if (ok_a) *next = 1;
    free(other);
    return ok_a || ok_b;
}

/* FAT will not rename over a file, so the older slot goes first; the newer
 * one stays whole until the save is complete. */
static int life_save(const Snapshot *s, const char *dir, int *next)
{
    char path[256];
    if (snprintf(path, sizeof path, "%s/%c", dir, 'A' + *next) >= (int)sizeof path) return 0;
    remove(path);
    if (!snapshot_save(s, path)) return 0;
    *next ^= 1;
    return 1;
}
