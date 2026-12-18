#ifndef PHASE_H
#define PHASE_H
#include <stdbool.h>
/* Опцыя стэнда: 3 фазных току + 3 фазных напружання.
 * Напружання ТОЛЬКІ праз ізаляваныя датчыкі тыпу LEM LV 25-P.
 * Сінхронная выбарка: ADC1+ADC2 dual simultaneous па таймеры,
 * інакш вуглы паміж фазамі паплывут ад зруху выбарак.
 * Лічым вектары Кларка току і напружання, амплітуды,
 * вуглы вектараў і зрух phi = angle(U)-angle(I). */
typedef struct{
    float ia,ib,ic,ua,ub,uc;
    float i_amp,u_amp,i_angle_deg,u_angle_deg,phi_deg;
    bool ok;
} phase_t;
void Phase_Init(void);
void Phase_Process(void);
const phase_t* Phase_Get(void);
void Phase_LogLine(void);
#endif
