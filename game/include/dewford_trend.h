#ifndef GUARD_DEWFORDTREND_H
#define GUARD_DEWFORDTREND_H

void InitDewfordTrend(void);
void UpdateDewfordTrendPerDay(u16 days);
bool8 TrySetTrendyPhrase(u16 *phrase);
void ReceiveDewfordTrendData(struct DewfordTrend *linkedTrends, size_t size, u8 unused);


// The adjective goes after the noun in Spanish.
#ifdef SPANISH
#define TREND_ADJECTIVE 1
#define TREND_NOUN      0
#else
#define TREND_ADJECTIVE 0
#define TREND_NOUN      1
#endif

#endif // GUARD_DEWFORDTREND_H
