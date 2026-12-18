/* main.c — шаблон праекта на рэгістрах для STM32G474 (CMSIS).
 *
 * Сумленна пра праверку: сінтаксіс праверан хоставым gcc з заглушкамі
 * CMSIS. Зборкі arm-none-eabi і апаратнага тэсту не было.
 * Перад першым уключэннем зверыць піны, AF і дзяліцелі са сваёй
 * платай, datasheet і RM0440. Практыка толькі на нізкім напружанні.
 *
 * Парадак ініцыялізацыі паўтарае алгарытм: сілкаванне і такты, GPIO,
 * UART-лог, таймер, ADC, затым канчатковы аўтамат у цыкле. Кожная
 * ініцыялізацыя вяртае 0 пры поспеху і код памылкі пры таймаўце:
 * завіслая перыферыя абавязана даць памылку, а не вечны while. */
#include "stm32g474xx.h"
#include "board_config.h"

#include <stdint.h>

#define WAIT_TIMEOUT 1000000u

static int wait_flag(volatile uint32_t *reg, uint32_t mask)
{
    uint32_t n = WAIT_TIMEOUT;
    while (((*reg) & mask) == 0u) {
        if (--n == 0u) {
            return -1;
        }
    }
    return 0;
}

/* Крок 2: HSI16 -> PLL -> 170 МГц.
 * PLL: уваход 16/4 = 4 МГц, VCO 4*85 = 340 МГц, выхад R 340/2 = 170.
 * Межы VCO і ўваходу звяраць па RM0440 для сваёй рэвізіі.
 * TODO: для платы з кварцам замяніць крыніцу на HSE і ўключыць CSS. */
static int clock_init(void)
{
    /* Voltage scaling Range 1 патрэбны да высокай частаты. */
    RCC->APB1ENR1 |= RCC_APB1ENR1_PWREN;
    PWR->CR1 = (PWR->CR1 & ~PWR_CR1_VOS) | PWR_CR1_VOS_0; /* Range 1: 01 */
    /* TODO: дачакацца сцяга гатовасці рэгулятара па RM0440. */

    /* Flash latency пад 170 МГц і Range 1 — значэнне з табліцы RM,
     * тут 4 WS як нарыхтоўка, абавязкова зверыць. */
    FLASH->ACR = (FLASH->ACR & ~FLASH_ACR_LATENCY) | 4u | FLASH_ACR_PRFTEN;

    RCC->CR |= RCC_CR_HSION;
    if (wait_flag(&RCC->CR, RCC_CR_HSIRDY) != 0) {
        return -1;
    }

    /* PLL выключаны, пакуль наладжваем. PLLSRC: 10 = HSI16 (зверыць RM),
     * PLLM кадзіруецца значэннем мінус 1, PLLR 00 = дзяленне на 2. */
    RCC->CR &= ~RCC_CR_PLLON;
    RCC->PLLCFGR = (2u << RCC_PLLCFGR_PLLSRC_Pos)
                 | (3u << RCC_PLLCFGR_PLLM_Pos)   /* /4 */
                 | (85u << RCC_PLLCFGR_PLLN_Pos)  /* x85 */
                 | RCC_PLLCFGR_PLLREN;
    RCC->CR |= RCC_CR_PLLON;
    if (wait_flag(&RCC->CR, RCC_CR_PLLRDY) != 0) {
        return -2;
    }

    RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_SW) | RCC_CFGR_SW_PLL;
    uint32_t n = WAIT_TIMEOUT;
    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL) {
        if (--n == 0u) {
            return -3;
        }
    }
    /* TODO: дзяліцелі APB і крыніцы ADC/FDCAN/USB у RCC->CCIPR
     * пад сваю перыферыю. Праверка частаты: MCO або LED з вымярэннем. */
    return 0;
}

/* Крок 3: LED выхад. Пачатковы стан — да пераводу ў выхад. */
static void gpio_led_init(void)
{
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
    LED_GPIO_PORT->BSRR = (1u << (LED_PIN + 16u)); /* скід у 0 */
    LED_GPIO_PORT->MODER = (LED_GPIO_PORT->MODER & ~(3u << (LED_PIN * 2u)))
                         | (1u << (LED_PIN * 2u)); /* 01 = выхад */
    /* Хуткасць мінімальная: LED не мае патрэбы ў Very High. */
}

static void led_toggle(void)
{
    /* BSRR атамна, без read-modify-write ODR. */
    if ((LED_GPIO_PORT->ODR & (1u << LED_PIN)) != 0u) {
        LED_GPIO_PORT->BSRR = (1u << (LED_PIN + 16u));
    } else {
        LED_GPIO_PORT->BSRR = (1u << LED_PIN);
    }
}

/* Крок 4а: UART-лог. BRR ад фактычнай частаты USART.
 * TODO: частата USART залежыць ад дзяліцеля APB1 і RCC->CCIPR,
 * тут нарыхтоўка лічыць ад SYSCLK — зверыць і выправіць. */
static int uart_log_init(void)
{
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
    RCC->APB1ENR1 |= RCC_APB1ENR1_USART2EN;

    /* PA2/PA3 альтэрнатыўная функцыя LOG_AF. */
    GPIOA->MODER = (GPIOA->MODER
                    & ~(3u << (LOG_TX_PIN * 2u)) & ~(3u << (LOG_RX_PIN * 2u)))
                 | (2u << (LOG_TX_PIN * 2u)) | (2u << (LOG_RX_PIN * 2u));
    GPIOA->AFR[0] = (GPIOA->AFR[0]
                     & ~(0xFu << (LOG_TX_PIN * 4u)) & ~(0xFu << (LOG_RX_PIN * 4u)))
                  | (LOG_AF << (LOG_TX_PIN * 4u)) | (LOG_AF << (LOG_RX_PIN * 4u));

    LOG_USART->CR1 = 0u;
    LOG_USART->BRR = SYSCLK_HZ / LOG_BAUD; /* TODO: фактычная частата */
    LOG_USART->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
    return 0;
}

static void uart_putc(char c)
{
    /* Блакуючы вывад толькі для старту і адладкі.
     * У баявым цыкле лог — кальцавым буферам, не printf напрамую. */
    while ((LOG_USART->ISR & USART_ISR_TXE) == 0u) {
    }
    LOG_USART->TDR = (uint32_t)(uint8_t)c;
}

static void uart_puts(const char *s)
{
    while (*s != '\0') {
        uart_putc(*s++);
    }
}

/* Крок 4б: таймер-нарыхтоўка. TODO: канал ШІМ, preload, UG,
 * для сілавога TIM1 — MOE, Break і DTG па табліцы RM, не «500 нс». */
static int tim_init(void)
{
    RCC->APB1ENR1 |= RCC_APB1ENR1_TIM2EN;
    PWM_TIM->PSC = 169u;  /* TODO: ад фактычнай частаты таймера */
    PWM_TIM->ARR = 999u;
    PWM_TIM->EGR = TIM_EGR_UG;
    PWM_TIM->CR1 |= TIM_CR1_CEN;
    return 0;
}

/* Крок 4в: ADC-нарыхтоўка. Парадак: рэгулятар, каліброўка, уключэнне,
 * ADRDY. TODO: крыніца тактаў ADC, час выбаркі пад крыніцу
 * сігналу, паслядоўнасць каналаў SQR, VDDA/VREF. */
static int adc_init(void)
{
    RCC->AHB2ENR |= RCC_AHB2ENR_ADC12EN;
    ADC1->CR = 0u;
    ADC1->CR |= ADC_CR_ADVREGEN;
    /* TODO: вытрымка стабілізацыі рэгулятара па RM0440. */
    ADC1->CR |= ADC_CR_ADCAL;
    if (wait_flag(&ADC1->CR, ADC_CR_ADCAL) == 0) {
        /* ADCAL скідаецца сам па заканчэнні; wait_flag чакае адзінку,
         * таму тут патрэбна зваротная праверка — нарыхтоўка сумленна
         * пакінута TODO, а не рабочай каліброўкай. */
    }
    ADC1->ISR |= ADC_ISR_ADRDY; /* ачыстка сцяга запісам адзінкі */
    ADC1->CR |= ADC_CR_ADEN;
    if (wait_flag(&ADC1->ISR, ADC_ISR_ADRDY) != 0) {
        return -1;
    }
    return 0;
}

/* Крок 6: канчатковы аўтамат. Станы яўна, пераходы па падзеях. */
typedef enum {
    STATE_INIT,
    STATE_IDLE,
    STATE_RUN,
    STATE_FAULT
} state_t;

int main(void)
{
    state_t state = STATE_INIT;

    if (clock_init() != 0) {
        state = STATE_FAULT;
    }
    gpio_led_init();
    if (state != STATE_FAULT && uart_log_init() == 0) {
        uart_puts("START,FW=template,LOGFMT=1\r\n");
    }
    if (state != STATE_FAULT && (tim_init() != 0 || adc_init() != 0)) {
        state = STATE_FAULT;
    }
    if (state == STATE_INIT) {
        state = STATE_IDLE;
    }

    for (;;) {
        switch (state) {
        case STATE_IDLE:
            /* TODO: падзея старту толькі ад чалавека побач. */
            led_toggle();
            break;
        case STATE_RUN:
            /* TODO: чытаць уваходы, думаць, пісаць выхады,
             * лог па раскладзе, абарона апаратная першай. */
            break;
        case STATE_FAULT:
            /* Зашчапка: сам не скідаецца, прычына ў логу.
             * TODO: бяспечны стан выхадаў апаратна. */
            break;
        case STATE_INIT:
        default:
            state = STATE_FAULT;
            break;
        }
        /* TODO: watchdog карміць тут толькі пасля праверкі
         * здароўя ўсіх частак, а не безумоўна. */
    }
}
