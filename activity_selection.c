// ============================================================
//   ACTIVITY SELECTION — Greedy Algorithm (C Backend)
//   Called by server.py, reads JSON from stdin, writes JSON
// ============================================================pyt

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

// ============================================================
// MEMBER 1 — Data Structure
// ============================================================

typedef struct {
    int  id;
    int  start;
    int  finish;
    char name[64];
} Activity;

// ============================================================
// MEMBER 2 — Sorting by Finish Time (Bubble Sort)
// ============================================================

void sortByFinishTime(Activity arr[], int n) {
    Activity temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j].finish > arr[j+1].finish) {
                temp       = arr[j];
                arr[j]     = arr[j+1];
                arr[j+1]   = temp;
            }
        }
    }
}

// ============================================================
// MEMBER 3 — Greedy Algorithm Core
// ============================================================

int greedySelect(Activity arr[], int n, int selected[]) {
    if (n == 0) return 0;
    int count      = 0;
    selected[count++] = 0;
    int lastFinish = arr[0].finish;

    for (int i = 1; i < n; i++) {
        if (arr[i].start >= lastFinish) {
            selected[count++] = i;
            lastFinish = arr[i].finish;
        }
    }
    return count;
}

// ============================================================
// MEMBER 4 — JSON Input Parser (reads from stdin)
// ============================================================

// Simple JSON field extractor — finds "key":value pairs
// Returns 1 on success, 0 on failure
int extractString(const char *json, const char *key, char *out, int maxlen) {
    char search[80];
    snprintf(search, sizeof(search), "\"%s\"", key);
    const char *p = strstr(json, search);
    if (!p) return 0;
    p += strlen(search);
    while (*p == ' ' || *p == ':') p++;
    if (*p == '"') {
        p++;
        int i = 0;
        while (*p && *p != '"' && i < maxlen - 1) out[i++] = *p++;
        out[i] = '\0';
        return 1;
    }
    return 0;
}

int extractInt(const char *json, const char *key, int *out) {
    char search[80];
    snprintf(search, sizeof(search), "\"%s\"", key);
    const char *p = strstr(json, search);
    if (!p) return 0;
    p += strlen(search);
    while (*p == ' ' || *p == ':') p++;
    *out = atoi(p);
    return 1;
}

// Parse array of activity objects from JSON
// Expected: [{"id":1,"name":"X","start":0,"finish":3}, ...]
int parseActivities(const char *json, Activity arr[]) {
    int count = 0;
    const char *p = strchr(json, '[');
    if (!p) return 0;

    while ((p = strchr(p, '{')) != NULL && count < MAX) {
        // Find closing brace for this object
        const char *end = strchr(p, '}');
        if (!end) break;

        int len = (int)(end - p) + 1;
        char obj[256];
        if (len >= (int)sizeof(obj)) { p = end + 1; continue; }
        strncpy(obj, p, len);
        obj[len] = '\0';

        Activity a;
        memset(&a, 0, sizeof(a));
        if (!extractInt(obj, "id",     &a.id))     { p = end + 1; continue; }
        if (!extractInt(obj, "start",  &a.start))  { p = end + 1; continue; }
        if (!extractInt(obj, "finish", &a.finish)) { p = end + 1; continue; }
        extractString(obj, "name", a.name, sizeof(a.name));
        if (strlen(a.name) == 0) snprintf(a.name, sizeof(a.name), "Activity %d", a.id);

        arr[count++] = a;
        p = end + 1;
    }
    return count;
}

// ============================================================
// MEMBER 5 — JSON Output Builder + Main
// ============================================================

// Escape special chars for JSON string safety
void jsonEscape(const char *src, char *dst, int maxlen) {
    int j = 0;
    for (int i = 0; src[i] && j < maxlen - 2; i++) {
        if (src[i] == '"')       { dst[j++] = '\\'; dst[j++] = '"'; }
        else if (src[i] == '\\') { dst[j++] = '\\'; dst[j++] = '\\'; }
        else                     { dst[j++] = src[i]; }
    }
    dst[j] = '\0';
}

int main() {
    // Read all of stdin
    char input[8192];
    int  total = 0;
    int  c;
    while ((c = fgetc(stdin)) != EOF && total < (int)sizeof(input) - 1)
        input[total++] = (char)c;
    input[total] = '\0';

    Activity activities[MAX];
    int selected[MAX];

    int n = parseActivities(input, activities);
    if (n == 0) {
        printf("{\"error\":\"No valid activities found in input.\",\"selected\":[],\"rejected\":[],\"steps\":[]}");
        return 0;
    }

    // Sort & run greedy
    sortByFinishTime(activities, n);
    int count = greedySelect(activities, n, selected);

    // Build selected set lookup
    int isSelected[MAX] = {0};
    for (int i = 0; i < count; i++)
        isSelected[selected[i]] = 1;

    // --- Build JSON output ---
    char out[16384];
    int  pos = 0;

    pos += snprintf(out + pos, sizeof(out) - pos, "{");

    // selected array
    pos += snprintf(out + pos, sizeof(out) - pos, "\"selected\":[");
    int first = 1;
    for (int i = 0; i < count; i++) {
        int idx = selected[i];
        char ename[128];
        jsonEscape(activities[idx].name, ename, sizeof(ename));
        pos += snprintf(out + pos, sizeof(out) - pos,
            "%s{\"id\":%d,\"name\":\"%s\",\"start\":%d,\"finish\":%d}",
            first ? "" : ",",
            activities[idx].id, ename,
            activities[idx].start, activities[idx].finish);
        first = 0;
    }
    pos += snprintf(out + pos, sizeof(out) - pos, "],");

    // rejected array
    pos += snprintf(out + pos, sizeof(out) - pos, "\"rejected\":[");
    first = 1;
    for (int i = 0; i < n; i++) {
        if (!isSelected[i]) {
            char ename[128];
            jsonEscape(activities[i].name, ename, sizeof(ename));
            pos += snprintf(out + pos, sizeof(out) - pos,
                "%s{\"id\":%d,\"name\":\"%s\",\"start\":%d,\"finish\":%d}",
                first ? "" : ",",
                activities[i].id, ename,
                activities[i].start, activities[i].finish);
            first = 0;
        }
    }
    pos += snprintf(out + pos, sizeof(out) - pos, "],");

    // sorted array (for timeline)
    pos += snprintf(out + pos, sizeof(out) - pos, "\"sorted\":[");
    for (int i = 0; i < n; i++) {
        char ename[128];
        jsonEscape(activities[i].name, ename, sizeof(ename));
        pos += snprintf(out + pos, sizeof(out) - pos,
            "%s{\"id\":%d,\"name\":\"%s\",\"start\":%d,\"finish\":%d,\"picked\":%s}",
            i == 0 ? "" : ",",
            activities[i].id, ename,
            activities[i].start, activities[i].finish,
            isSelected[i] ? "true" : "false");
    }
    pos += snprintf(out + pos, sizeof(out) - pos, "],");

    // steps log
    pos += snprintf(out + pos, sizeof(out) - pos, "\"steps\":[");
    pos += snprintf(out + pos, sizeof(out) - pos,
        "{\"type\":\"info\",\"text\":\"Sorted %d activities by finish time.\"},", n);

    char ename[128];
    jsonEscape(activities[selected[0]].name, ename, sizeof(ename));
    pos += snprintf(out + pos, sizeof(out) - pos,
        "{\"type\":\"sel\",\"text\":\"Pick \\\"%s\\\" [%d\\u2192%d] \\u2014 earliest finish.\"}",
        ename, activities[selected[0]].start, activities[selected[0]].finish);

    int lastFinish = activities[selected[0]].finish;
    int si = 1;
    for (int i = 1; i < n; i++) {
        char en[128];
        jsonEscape(activities[i].name, en, sizeof(en));
        if (isSelected[i]) {
            pos += snprintf(out + pos, sizeof(out) - pos,
                ",{\"type\":\"sel\",\"text\":\"\\u2714 \\\"%s\\\" [%d\\u2192%d] \\u2014 start %d \\u2265 last finish %d. Selected.\"}",
                en, activities[i].start, activities[i].finish,
                activities[i].start, lastFinish);
            lastFinish = activities[i].finish;
            si++;
        } else {
            pos += snprintf(out + pos, sizeof(out) - pos,
                ",{\"type\":\"rej\",\"text\":\"\\u2718 \\\"%s\\\" [%d\\u2192%d] \\u2014 start %d < last finish %d. Skipped.\"}",
                en, activities[i].start, activities[i].finish,
                activities[i].start, lastFinish);
        }
    }

    pos += snprintf(out + pos, sizeof(out) - pos, "],");
    pos += snprintf(out + pos, sizeof(out) - pos,
        "\"total\":%d,\"selectedCount\":%d,\"rejectedCount\":%d", n, count, n - count);
    pos += snprintf(out + pos, sizeof(out) - pos, "}");

    printf("%s", out);
    return 0;
}
