#ifndef HX_MP4_TIMELINE_H
#define HX_MP4_TIMELINE_H

#include "hx_ft2_adapter.h"

typedef enum HxMp4TimelineResult {
HX_MP4_TIMELINE_CONTINUE,
HX_MP4_TIMELINE_END,
HX_MP4_TIMELINE_NO_MEMORY
} HxMp4TimelineResult;

typedef struct HxMp4RowVisit {
uint64_t hash;
uint8_t key[6 + 2 * MAX_CHANNELS];
} HxMp4RowVisit;

typedef struct HxMp4Timeline {
HxMp4RowVisit *visits;
size_t count;
size_t capacity;
} HxMp4Timeline;

static size_t hx_mp4_timeline_slot(const HxMp4RowVisit *visits, size_t capacity,
const HxMp4RowVisit *row)
{
size_t mask = capacity - 1;
size_t slot = (size_t)row->hash & mask;
while (visits[slot].hash != 0 &&
(visits[slot].hash != row->hash ||
memcmp(visits[slot].key, row->key, sizeof(row->key)) != 0))
slot = (slot + 1) & mask;
return slot;
}

static bool hx_mp4_timeline_grow(HxMp4Timeline *timeline)
{
size_t capacity = timeline->capacity != 0 ? timeline->capacity * 2 : 1024;
HxMp4RowVisit *visits;
size_t i;
if (capacity < timeline->capacity || capacity > SIZE_MAX / sizeof(*visits))
return false;
visits = calloc(capacity, sizeof(*visits));
if (visits == NULL)
return false;
for (i = 0; i < timeline->capacity; ++i) {
const HxMp4RowVisit *row = &timeline->visits[i];
if (row->hash != 0)
visits[hx_mp4_timeline_slot(visits, capacity, row)] = *row;
}
free(timeline->visits);
timeline->visits = visits;
timeline->capacity = capacity;
return true;
}



static HxMp4TimelineResult hx_mp4_timeline_visit(HxMp4Timeline *timeline,
const HxFt2State *decoder)
{
const song_t *song = &decoder->song;
HxMp4RowVisit row = {0};
size_t channel, i, slot;
uint64_t hash = UINT64_C(14695981039346656037);
if (song->speed == 0)
return HX_MP4_TIMELINE_END;
if (song->tick != 1 || song->pattDelTime2 != 0)
return HX_MP4_TIMELINE_CONTINUE;
row.key[0] = (uint8_t)song->songPos;
row.key[1] = (uint8_t)song->pattNum;
row.key[2] = (uint8_t)song->row;
row.key[3] = song->pBreakPos;
row.key[4] = song->pattDelTime;
row.key[5] = song->pBreakFlag | (song->posJumpFlag << 1) | (decoder->bxxOverflow << 2);
for (channel = 0; channel < (size_t)song->numChannels; ++channel) {
row.key[6 + 2 * channel] = decoder->channel[channel].patternLoopStartRow;
row.key[7 + 2 * channel] = decoder->channel[channel].patternLoopCounter;
}
for (i = 0; i < 6 + 2 * channel; ++i)
hash = (hash ^ row.key[i]) * UINT64_C(1099511628211);
row.hash = hash != 0 ? hash : 1;
if (timeline->capacity == 0 && !hx_mp4_timeline_grow(timeline))
return HX_MP4_TIMELINE_NO_MEMORY;
slot = hx_mp4_timeline_slot(timeline->visits, timeline->capacity, &row);
if (timeline->visits[slot].hash != 0)
return HX_MP4_TIMELINE_END;
if (timeline->count >= timeline->capacity - timeline->capacity / 4) {
if (!hx_mp4_timeline_grow(timeline))
return HX_MP4_TIMELINE_NO_MEMORY;
slot = hx_mp4_timeline_slot(timeline->visits, timeline->capacity, &row);
}
timeline->visits[slot] = row;
++timeline->count;
return HX_MP4_TIMELINE_CONTINUE;
}

static void hx_mp4_timeline_free(HxMp4Timeline *timeline)
{
free(timeline->visits);
}

#endif
