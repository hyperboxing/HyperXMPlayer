#ifndef XM_NORMALIZATION_H
#define XM_NORMALIZATION_H

#include <math.h>

enum {
HX_NORMALIZATION_RATE = 48000,
HX_NORMALIZATION_MAX_FRAMES = HX_NORMALIZATION_RATE * 60 * 10,
HX_LOUDNESS_HOP_FRAMES = HX_NORMALIZATION_RATE / 10,
HX_LOUDNESS_BLOCK_HOPS = 4,
HX_LOUDNESS_MAX_BLOCKS = HX_NORMALIZATION_MAX_FRAMES / HX_LOUDNESS_HOP_FRAMES -
HX_LOUDNESS_BLOCK_HOPS + 1
};

typedef struct HxKWeighting {
double shelf_delay[2];
double high_pass_delay[2];
} HxKWeighting;

typedef struct HxLoudnessScan {
HxKWeighting left, right;
unsigned frames;
unsigned hop_frames;
unsigned completed_hops;
unsigned block_count;
double sample_peak;
double hop_energy;
double completed_energy;
double recent_energy[HX_LOUDNESS_BLOCK_HOPS];
double block_power[HX_LOUDNESS_MAX_BLOCKS];
} HxLoudnessScan;

static inline double hx_loudness_weight(HxKWeighting *filter, double sample)
{

double shelf = 1.53512485958697 * sample + filter->shelf_delay[0];
double weighted = shelf + filter->high_pass_delay[0];
filter->shelf_delay[0] = -2.69169618940638 * sample + 1.69065929318241 * shelf +
filter->shelf_delay[1];
filter->shelf_delay[1] = 1.19839281085285 * sample - 0.73248077421585 * shelf;
filter->high_pass_delay[0] = -2.0 * shelf + 1.99004745483398 * weighted +
filter->high_pass_delay[1];
filter->high_pass_delay[1] = shelf - 0.99007225036621 * weighted;
return weighted;
}

static inline void hx_loudness_trim_filter(HxKWeighting *filter)
{

unsigned i;
for (i = 0; i < 2; ++i) {
if (fabs(filter->shelf_delay[i]) < 1e-100)
filter->shelf_delay[i] = 0.0;
if (fabs(filter->high_pass_delay[i]) < 1e-100)
filter->high_pass_delay[i] = 0.0;
}
}

static inline void hx_loudness_scan_add(HxLoudnessScan *scan, const float *left,
const float *right, unsigned frames, float mix_scale)
{
const unsigned remaining = HX_NORMALIZATION_MAX_FRAMES - scan->frames;
unsigned position = 0;
if (frames > remaining)
frames = remaining;
scan->frames += frames;
while (position < frames) {
unsigned end = position + HX_LOUDNESS_HOP_FRAMES - scan->hop_frames;
if (end > frames)
end = frames;
scan->hop_frames += end - position;
for (; position < end; ++position) {
double left_sample = (double)left[position] * mix_scale;
double right_sample = (double)right[position] * mix_scale;
double weighted_left = hx_loudness_weight(&scan->left, left_sample);
double weighted_right = hx_loudness_weight(&scan->right, right_sample);
if (fabs(left_sample) > scan->sample_peak)
scan->sample_peak = fabs(left_sample);
if (fabs(right_sample) > scan->sample_peak)
scan->sample_peak = fabs(right_sample);
scan->hop_energy += weighted_left * weighted_left + weighted_right * weighted_right;
}
hx_loudness_trim_filter(&scan->left);
hx_loudness_trim_filter(&scan->right);
if (scan->hop_frames == HX_LOUDNESS_HOP_FRAMES) {

scan->recent_energy[scan->completed_hops % HX_LOUDNESS_BLOCK_HOPS] = scan->hop_energy;
scan->completed_energy += scan->hop_energy;
scan->completed_hops++;
scan->hop_frames = 0;
scan->hop_energy = 0.0;
if (scan->completed_hops >= HX_LOUDNESS_BLOCK_HOPS) {
double energy = scan->recent_energy[0] + scan->recent_energy[1] +
scan->recent_energy[2] + scan->recent_energy[3];
scan->block_power[scan->block_count++] = energy /
(HX_LOUDNESS_BLOCK_HOPS * HX_LOUDNESS_HOP_FRAMES);
}
}
}
}

static inline float hx_loudness_scan_gain(const HxLoudnessScan *scan)
{
const double target_lufs = -18.0;
const double peak_ceiling_dbfs = -1.0;
const double absolute_gate = pow(10.0, (-70.0 + 0.691) / 10.0);
const double peak_ceiling = pow(10.0, peak_ceiling_dbfs / 20.0);
double sum = 0.0;
double power;
double gain = 1.0;
unsigned count = 0;
unsigned block;

if (scan->sample_peak == 0.0)
return 1.0f;

for (block = 0; block < scan->block_count; ++block) {
if (scan->block_power[block] > absolute_gate) {
sum += scan->block_power[block];
count++;
}
}


power = (scan->completed_energy + scan->hop_energy) / scan->frames;
if (count != 0) {
const double relative_gate = 0.1 * (sum / count);
const double gate = fmax(absolute_gate, relative_gate);
sum = 0.0;
count = 0;
for (block = 0; block < scan->block_count; ++block) {
if (scan->block_power[block] > gate) {
sum += scan->block_power[block];
count++;
}
}
power = sum / count;
}

if (power > 0.0) {
const double target_power = pow(10.0, (target_lufs + 0.691) / 10.0);
gain = sqrt(target_power / power);
}
return (float)fmin(gain, peak_ceiling / scan->sample_peak);
}

#endif
