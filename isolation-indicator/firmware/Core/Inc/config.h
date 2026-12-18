#ifndef CONFIG_H
#define CONFIG_H
/* Усе парогі, каэфіцыенты і піны — толькі тут.
 * Мяняеш жалеза або парогі — правіш гэты файл, а не код па ўсім праекце. */

/* --- Аналагавы ўваход ---
 * Дзельнік кожнага канала: HV -> [3 x 330 кОм паслядоўна, высокавольтныя] -> вузел АЦП ->
 * 3.3 кОм -> апорныя 1.65 В (сярэдзіна сілкавання, буфер на АУ).
 * Зрушэнне ў сярэдзіну патрэбна, таму што мінус шыны адмоўны да кузава,
 * а АЦП адмоўных напружанняў не мерае.
 * U_hv = (U_adc - 1.65 В) * (R_top + R_bottom) / R_bottom, R_top=990 кОм, R_bottom=3.3 кОм => 301.
 * Калібраваць па факце на стэндзе. */
#define CFG_DIVIDER_RATIO_X100   30100   /* 301.00 */
#define CFG_MIDREF_MV            1650
#define CFG_ADC_VREF_MV          3300
#define CFG_ADC_FULL_SCALE       4095

/* Супраціўленне дзельніка да кузава, кОм. Парадак важны: яно супастаўнае з парогамі
 * ізаляцыі (0.5-10 МОм), інакш зрух альбо не бачны, альбо адразу сыходзіць у прабой.
 * Ток дзельніка пры 400 В: ~0.4 мА. */
#define CFG_DIVIDER_TO_CHASSIS_KOHM 990

/* --- Парогі станаў па |D|, дзе D = (U+ + U-) / (U+ - U-), у праміле ---
 * D=0: кузаў роўна пасярэдзіне. |D| расце пры ўцечцы з аднаго боку. */
#define CFG_D_EXCELLENT_PERMILLE 50    /* <5%  выдатна, як новая */
#define CFG_D_GOOD_PERMILLE      150   /* <15% добра */
#define CFG_D_MARGINAL_PERMILLE  350   /* <35% здавальняюча, на мяжы; вышэй — прабой */
#define CFG_D_HYSTERESIS_PERMILLE 20   /* гістэрэзіс 2%, каб шкала не тузалася на мяжы */

/* Ніжэй гэтага напружання шын лічым: кантактары разамкнёныя, мераць няма чаго. */
#define CFG_MIN_BUS_VOLTAGE_V    50
/* Вышэй гэтага — аварыя ўваходу (абрыў ніжняга рэзістара, прабой дзельніка). */
#define CFG_MAX_BUS_VOLTAGE_V    1000

/* --- Перыяды, мс --- */
#define CFG_SAMPLE_PERIOD_MS     10
#define CFG_EVAL_PERIOD_MS       100
#define CFG_UART_PERIOD_MS       1000
#define CFG_AVG_SAMPLES          32    /* усярэдненне АЦП, акно ~320 мс */

/* --- Піны (STM32G031K8T6, LQFP32) ---
 * PA0 = ADC IN0  канал U+ ; PA1 = ADC IN1 канал U- ; PA3 = ADC IN3 кантроль апоры 1.65 В
 * PA2 = USART2 TX да логера (AF1)
 * PB0..PB4 = святлодыёды шкалы, PB5 = пішчалка праз транзістар */
#define CFG_LED_PORT_BASE  0x50000400UL /* GPIOB */
#define CFG_LED_EXCELLENT  0
#define CFG_LED_GOOD       1
#define CFG_LED_MARGINAL   2
#define CFG_LED_NO_MEASURE 3
#define CFG_LED_BREAKDOWN  4
#define CFG_BUZZER_PIN     5

#define CFG_UART_BAUD      115200
#define CFG_FIRMWARE_VERSION "1.0"
#endif
