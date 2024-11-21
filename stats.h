#pragma once
#ifndef STATS_H
#define STATS_H

// Function declarations
void Stats_SetTime(float elapsed_time);
void Stats_GetFormattedTime(char* buffer, size_t buffer_size);
void Stats_Init(void);
void Stats_Update(void);
void Stats_Exit(void);
#endif // STATS_H


