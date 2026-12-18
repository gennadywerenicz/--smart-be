#include "thermo_logic.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    /* Прымерная табліца NTC 10k B3950, Rfix=10k, NTC да GND. Каліброваць па датчыку. */
    static const ntc_point_t table[] = {
        {3156,0},{2738,100},{2278,200},{1825,300},{1419,400},{1081,500},
        {815,600},{613,700},{462,800},{350,900},{267,1000}};
    /* Кусочно-лінейная шкала: нахіл, знак, акругленне, большыя значэння. */
    static const interp_point_t scale[] = {{0,0},{10,1000},{20,500}};
    int32_t y;
    assert(interp_piecewise_i32(5, scale, 3, &y) && y == 500);
    assert(interp_piecewise_i32(15, scale, 3, &y) && y == 750);
    assert(!interp_piecewise_i32(21, scale, 3, &y));
    static const interp_point_t round_scale[] = {{0,0},{2,1},{4,-1}};
    assert(interp_piecewise_i32(1, round_scale, 3, &y) && y == 1);
    assert(interp_piecewise_i32(3, round_scale, 3, &y) && y == 0);
    static const interp_point_t neg_round[] = {{0,0},{2,-1}};
    assert(interp_piecewise_i32(1, neg_round, 2, &y) && y == -1);
    static const interp_point_t wide[] = {{0,0},{2000000000,2000000000}};
    assert(interp_piecewise_i32(1000000000, wide, 2, &y) && y == 1000000000);
    static const interp_point_t bad[] = {{0,0},{0,1}};
    assert(!interp_piecewise_i32(0, bad, 2, &y));

    /* EMA: ініцыялізацыя першым замерам, K=4, акругленне, мёртвая зона. */
    ema_i32_t ema = {0};
    int32_t y100;
    assert(!ema_i32_step(&ema, 4500, 0, &y100) && !ema.ready);
    assert(ema_i32_step(&ema, 4500, 4, &y100) && y100 == 4500);
    assert(ema_i32_step(&ema, 4700, 4, &y100) && y100 == 4550);
    assert(ema_i32_step(&ema, 4400, 4, &y100) && y100 == 4513);
    assert(ema_i32_step(&ema, 4600, 4, &y100) && y100 == 4534);
    assert(ema_i32_step(&ema, 4500, 4, &y100) && y100 == 4526);
    /* Скачок 45 -> 49 C: рэшта 0,75 C не губляецца, фільтр не захрасае. */
    ema_i32_t ema_jump = {0};
    assert(ema_i32_step(&ema_jump, 4500, 4, &y100) && y100 == 4500);
    assert(ema_i32_step(&ema_jump, 4900, 4, &y100) && y100 == 4600);
    assert(ema_i32_step(&ema_jump, 4900, 4, &y100) && y100 == 4675);
    assert(ema_i32_step(&ema_jump, 4900, 4, &y100) && y100 == 4731);
    /* K=16 павольней K=4: першы крок таго ж скачка толькі да 45,25 C. */
    ema_i32_t ema_slow = {0};
    assert(ema_i32_step(&ema_slow, 4500, 16, &y100) && y100 == 4500);
    assert(ema_i32_step(&ema_slow, 4900, 16, &y100) && y100 == 4525);
    ema_i32_t ema_small = {0};
    assert(ema_i32_step(&ema_small, 4500, 4, &y100) && y100 == 4500);
    for (int i = 0; i < 20; i++)
        assert(ema_i32_step(&ema_small, 4501, 4, &y100));
    assert(y100 == 4501); /* Q8-стан не захрасае на розніцы 1 */
    ema_i32_t ema_neg = {0};
    assert(ema_i32_step(&ema_neg, -4500, 4, &y100) && y100 == -4500);
    for (int i = 0; i < 20; i++)
        assert(ema_i32_step(&ema_neg, -4501, 4, &y100));
    assert(y100 == -4501);
    ema_i32_t ema_k1 = {0};
    assert(ema_i32_step(&ema_k1, 100, 1, &y100) && y100 == 100);
    assert(ema_i32_step(&ema_k1, -200, 1, &y100) && y100 == -200);

    /* EMA x16 (Q4): рэшта ў стане, выхад акругляецца, знак сіметрычен. */
    ema_q4_t q4 = {0};
    int32_t y_deg;
    assert(!ema_q4_step(&q4, 45, 0, &y_deg) && !q4.ready);
    assert(ema_q4_step(&q4, 45, 4, &y_deg) && y_deg == 45 && q4.y_x16 == 720);
    assert(ema_q4_step(&q4, 49, 4, &y_deg) && y_deg == 46 && q4.y_x16 == 736);
    assert(ema_q4_step(&q4, 49, 4, &y_deg) && y_deg == 47 && q4.y_x16 == 748);
    ema_q4_t q4_neg = {0};
    assert(ema_q4_step(&q4_neg, -45, 4, &y_deg) && y_deg == -45 &&
           q4_neg.y_x16 == -720);
    assert(ema_q4_step(&q4_neg, -49, 4, &y_deg) && y_deg == -46 &&
           q4_neg.y_x16 == -736);
    assert(ema_q4_step(&q4_neg, -49, 4, &y_deg) && y_deg == -47 &&
           q4_neg.y_x16 == -748);
    /* Малая розніца пры K=16 не захрасае: сырая розніца 16 дае крок 1. */
    ema_q4_t q4_small = {0};
    assert(ema_q4_step(&q4_small, 44, 16, &y_deg) && q4_small.y_x16 == 704);
    assert(ema_q4_step(&q4_small, 45, 16, &y_deg) && q4_small.y_x16 == 705);
    /* Уваход па-за int32_t пасля x16 адхіляецца, стан не мяняецца. */
    ema_q4_t q4_big = {0};
    assert(!ema_q4_step(&q4_big, 200000000, 4, &y_deg) && !q4_big.ready);
    assert(ema_q4_step(&q4_big, 134217727, 4, &y_deg) &&
           q4_big.y_x16 == 2147483632);

    /* Oversampling: сума, зрух, акругленне, шкала і перапаўненне. */
    uint16_t alt16[16];
    for (int i = 0; i < 16; i++) alt16[i] = (uint16_t)(2000 + (i & 1));
    uint32_t ovs;
    assert(oversample_sum_shift_u16(alt16, 16, 2, &ovs) && ovs == 8002);
    assert(oversample_sum_shift_u16(alt16, 16, 4, &ovs) && ovs == 2001);
    assert(oversample_sum_shift_u16(alt16, 16, 0, &ovs) && ovs == 32008);
    uint16_t full256[256];
    for (int i = 0; i < 256; i++) full256[i] = 4095;
    assert(oversample_sum_shift_u16(full256, 256, 4, &ovs) && ovs == 65520);
    assert(oversample_sum_shift_u16(full256, 256, 8, &ovs) && ovs == 4095);
    assert(!oversample_sum_shift_u16(alt16, 15, 2, &ovs));
    assert(!oversample_sum_shift_u16(alt16, 16, 9, &ovs));
    assert(!oversample_sum_shift_u16(0, 16, 2, &ovs));

    int16_t t;
    assert(ntc_temp_x10(815, table, 11, &t) && t == 600);
    assert(ntc_temp_x10(714, table, 11, &t) && t > 645 && t < 655);
    assert(!ntc_temp_x10(4095, table, 11, &t));
    assert(!ntc_temp_x10(0, table, 11, &t));

    tz1_cfg_t c1 = {600, 550, 3, 5, 6554}; /* alpha прыкладна 0.2 */
    tz1_t s; tz1_init(&s);
    assert(!tz1_step(&s, &c1, true, 599, 0));
    for (int i = 0; i < 20; i++) tz1_step(&s, &c1, true, 601, i * 100);
    assert(s.fan_on);
    for (int i = 0; i < 20; i++) tz1_step(&s, &c1, true, 551, 2000 + i * 100);
    assert(s.fan_on); /* гістэрэзіс: 55.1 яшчэ не выключэнне */
    for (int i = 0; i < 30; i++) tz1_step(&s, &c1, true, 540, 4000 + i * 100);
    assert(!s.fan_on);
    assert(!tz1_step(&s, &c1, false, 0, 8000));
    assert(!tz1_step(&s, &c1, false, 0, 8100));
    assert(tz1_step(&s, &c1, false, 0, 8200) && s.fault);
    for (int i = 0; i < 4; i++) assert(tz1_step(&s, &c1, true, 300, 8300 + i * 100));
    assert(!tz1_step(&s, &c1, true, 300, 8700) && !s.fault);
    /* Дрэнныя замеры і добрыя пры FAULT фільтр не рухаюць. */
    tz1_t sf; tz1_init(&sf);
    assert(!tz1_step(&sf, &c1, true, 450, 0) && sf.temp_filt_x100 == 4500);
    for (int i = 0; i < 3; i++) tz1_step(&sf, &c1, false, 0, 100 + i * 100);
    assert(sf.fault && sf.temp_filt_x100 == 4500);
    for (int i = 0; i < 4; i++) tz1_step(&sf, &c1, true, 300, 400 + i * 100);
    assert(sf.fault && sf.temp_filt_x100 == 4500);
    assert(!tz1_step(&sf, &c1, true, 300, 800) && !sf.fault &&
           sf.temp_filt_x100 == 3000); /* пераініцыалізацыя пры аднаўленні */

    tz1_manual_test(&s, 10000, 3000);
    assert(tz1_step(&s, &c1, true, 300, 12999));
    assert(!tz1_step(&s, &c1, true, 300, 13000));

    /* ТЗ-2: карта 50..70 C, мінімум 20%, старт 30% на 300 мс,
       разгон 1000 праміле/з, тармажэнне 250/з, FAULT без рампы. */
    tz2_cfg_t c2 = {500, 700, 200, 300, 300, 1000, 250, 0};
    assert(tz2_target_permille(&c2, 500, false, false) == 0);
    assert(tz2_target_permille(&c2, 510, false, false) == 200);
    assert(tz2_target_permille(&c2, 550, false, false) == 250);
    assert(tz2_target_permille(&c2, 599, false, false) == 495);
    assert(tz2_target_permille(&c2, 600, false, false) == 500);
    assert(tz2_target_permille(&c2, 650, false, false) == 750);
    assert(tz2_target_permille(&c2, 700, false, false) == 1000);
    assert(tz2_target_permille(&c2, 300, true, false) == 1000);
    assert(tz2_target_permille(&c2, 300, false, true) == 1000);
    tz2_cfg_t c2_bad = c2; c2_bad.full_x10 = c2_bad.start_x10;
    assert(tz2_target_permille(&c2_bad, 300, false, false) == 1000);

    /* Лінейная рампа: з нуля спачатку стартавыя 300, далей роўна
       +100 праміле за 100 мс і дакладнае пападанне ў мэту без хваста EMA. */
    tz2_t r = {0};
    assert(tz2_ramp_step(&r, &c2, 1000, false, 100) == 400);
    assert(tz2_ramp_step(&r, &c2, 1000, false, 100) == 500);
    assert(tz2_ramp_step(&r, &c2, 1000, false, 500) == 1000);
    assert(tz2_ramp_step(&r, &c2, 1000, false, 100) == 1000);
    /* Тармажэнне асобнай хуткасцю 250/з: -25 за 100 мс. */
    assert(tz2_ramp_step(&r, &c2, 0, false, 100) == 975);
    assert(tz2_ramp_step(&r, &c2, 0, false, 900) == 750);
    assert(tz2_ramp_step(&r, &c2, 0, false, 10000) == 0);

    /* Малая мэта ніжэй стартавай: імпульс 300 на зададзены час,
       потым спуск звычайнай рампай тармажэння да 200. */
    tz2_t kick = {0};
    assert(tz2_ramp_step(&kick, &c2, 200, false, 100) == 300);
    assert(tz2_ramp_step(&kick, &c2, 200, false, 100) == 300);
    assert(tz2_ramp_step(&kick, &c2, 200, false, 200) == 300);
    assert(tz2_ramp_step(&kick, &c2, 200, false, 100) == 275);
    assert(tz2_ramp_step(&kick, &c2, 200, false, 100) == 250);

    /* Павольная рампа не ўскоряецца мінімумам 1 праміле/выклік:
       5 праміле/з за 100 мс дае 0,5 праміле у дакладным стане. */
    tz2_cfg_t c2_slow = {500, 700, 0, 0, 0, 5, 5, 0};
    tz2_t slow = {0};
    assert(tz2_ramp_step(&slow, &c2_slow, 1000, false, 100) == 1);
    assert(slow.duty_milli_permille == 500);
    assert(tz2_ramp_step(&slow, &c2_slow, 1000, false, 100) == 1);
    assert(slow.duty_milli_permille == 1000);

    /* FAULT: пры fault_ramp=0 адразу 100% з любога стану і пасярод kick. */
    tz2_t rf = {0};
    assert(tz2_ramp_step(&rf, &c2, 200, false, 100) == 300);
    assert(tz2_ramp_step(&rf, &c2, 0, true, 100) == 1000);
    /* Калі жыўленне не трымае пуск, аварыйная хуткасць канчаткова і асобна. */
    tz2_cfg_t c2_fault = c2; c2_fault.fault_ramp_permille_per_s = 5000;
    tz2_t rf2 = {0};
    assert(tz2_ramp_step(&rf2, &c2_fault, 0, true, 100) == 500);
    assert(tz2_ramp_step(&rf2, &c2_fault, 0, true, 100) == 1000);

    /* CCR ад перыяду ARR+1: ARR=999, 50% -> 500, 100% -> 1000. */
    assert(tz2_ccr_from_permille(999, 0) == 0);
    assert(tz2_ccr_from_permille(999, 250) == 250);
    assert(tz2_ccr_from_permille(999, 500) == 500);
    assert(tz2_ccr_from_permille(999, 1000) == 1000);
    assert(tz2_ccr_from_permille(0, 500) == 1); /* акругленне да бліжэйшаму */
    assert(tz2_ccr_from_permille(65535, 1000) == 65536);
    /* ТЗ-3: два NTC. alpha=1 для дзецермінірованных тэмператур у тэстах. */
    tz3_cfg_t c3 = {
        .table = {table, table}, .table_count = {11, 11},
        .offset_x10 = {0, 0}, .weight_permille = {500, 500},
        .combine_mode = TZ3_COMBINE_AVERAGE,
        .disagreement_warn_x10 = 150, .disagreement_clear_x10 = 100,
        .fault_bad_needed = 3, .fault_good_needed = 2,
        .disagreement_bad_needed = 3, .disagreement_good_needed = 2,
        .ema_alpha_q15 = 32768, .max_jump_x10 = 0};
    tz3_t s3; tz3_out_t o3;
    tz3_init(&s3);
    uint16_t adc_50_60[2] = {1081, 815}; /* 50 і 60 C */
    assert(tz3_step(&s3, &c3, adc_50_60, &o3));
    assert(o3.control_valid && !o3.degraded && !o3.protective_100);
    assert(o3.sensor_temp_x10[0] == 500 && o3.sensor_temp_x10[1] == 600);
    assert(o3.control_temp_x10 == 550); /* сярэдняе саізмерімых кропак */

    tz3_cfg_t c3_max = c3; c3_max.combine_mode = TZ3_COMBINE_MAX;
    tz3_init(&s3);
    assert(tz3_step(&s3, &c3_max, adc_50_60, &o3));
    assert(o3.control_temp_x10 == 600); /* гарачая кропка не ўсярэдняецца ўніз */

    tz3_cfg_t c3_w = c3;
    c3_w.combine_mode = TZ3_COMBINE_WEIGHTED;
    c3_w.weight_permille[0] = 750; c3_w.weight_permille[1] = 250;
    c3_w.disagreement_warn_x10 = 250; c3_w.disagreement_clear_x10 = 200;
    uint16_t adc_60_40[2] = {815, 1419};
    tz3_init(&s3);
    assert(tz3_step(&s3, &c3_w, adc_60_40, &o3));
    assert(o3.control_temp_x10 == 550); /* 0,75*60 + 0,25*40 */
    c3_w.weight_permille[0] = 0; c3_w.weight_permille[1] = 0;
    tz3_init(&s3);
    assert(tz3_step(&s3, &c3_w, adc_60_40, &o3));
    assert(o3.config_error && o3.control_temp_x10 == 600);

    /* Індзівідуальная каліброўка: адзін код ADC, папраўкі +1 і -1 C. */
    tz3_cfg_t c3_cal = c3;
    c3_cal.offset_x10[0] = 10; c3_cal.offset_x10[1] = -10;
    uint16_t adc_60_60[2] = {815, 815};
    tz3_init(&s3);
    assert(tz3_step(&s3, &c3_cal, adc_60_60, &o3));
    assert(o3.sensor_temp_x10[0] == 610 && o3.sensor_temp_x10[1] == 590);
    assert(o3.control_temp_x10 == 600);

    /* Разыходжанне: максімум адразу, дыягностыка пасля 3 цыклаў,
       зняцце пасля 2 цыклаў ніжэй clear-парога. */
    tz3_cfg_t c3_dis = c3;
    c3_dis.disagreement_warn_x10 = 50; c3_dis.disagreement_clear_x10 = 30;
    tz3_init(&s3);
    assert(tz3_step(&s3, &c3_dis, adc_50_60, &o3));
    assert(o3.disagreement_now && !o3.disagreement);
    assert(o3.control_temp_x10 == 600); /* не ціхое сярэдняе 55 */
    assert(tz3_step(&s3, &c3_dis, adc_50_60, &o3) && !o3.disagreement);
    assert(tz3_step(&s3, &c3_dis, adc_50_60, &o3) && o3.disagreement);
    uint16_t adc_57_60[2] = {895, 815}; /* прыкладна 57 і 60 C, розніца 3 C */
    assert(tz3_step(&s3, &c3_dis, adc_57_60, &o3));
    assert(o3.disagreement && o3.control_temp_x10 == 600);
    assert(tz3_step(&s3, &c3_dis, adc_57_60, &o3));
    assert(!o3.disagreement && o3.control_temp_x10 == 585);

    /* Адзін дрэнны: дзеградацыя на другім, FAULT першага пасля 3 замераў,
       аднаўленне пасля 2 добрых. Дрэнны замер EMA не рухае. */
    tz3_init(&s3);
    assert(tz3_step(&s3, &c3, adc_60_60, &o3));
    uint16_t adc_bad_60[2] = {4095, 815};
    assert(tz3_step(&s3, &c3, adc_bad_60, &o3));
    assert(o3.degraded && o3.control_temp_x10 == 600 && !o3.sensor_fault[0]);
    assert(o3.sensor_temp_x10[0] == 600);
    assert(tz3_step(&s3, &c3, adc_bad_60, &o3) && !o3.sensor_fault[0]);
    assert(tz3_step(&s3, &c3, adc_bad_60, &o3) && o3.sensor_fault[0]);
    assert(o3.degraded && !o3.protective_100 && o3.control_temp_x10 == 600);
    assert(tz3_step(&s3, &c3, adc_60_60, &o3));
    assert(o3.degraded && o3.sensor_fault[0]); /* першы добры толькі падлік */
    assert(tz3_step(&s3, &c3, adc_60_60, &o3));
    assert(!o3.degraded && !o3.sensor_fault[0] && o3.control_temp_x10 == 600);

    /* Абодва дрэнныя: ахоўныя 100% адразу, fault_both пасля лічыльнікаў.
       Адзін васстановіўшыйся датчык вяртае дзеградзірованнае кіраванне. */
    tz3_init(&s3);
    uint16_t adc_bad_bad[2] = {4095, 0};
    assert(tz3_step(&s3, &c3, adc_bad_bad, &o3));
    assert(o3.protective_100 && !o3.control_valid && !o3.fault_both);
    assert(tz3_step(&s3, &c3, adc_bad_bad, &o3) && o3.protective_100);
    assert(tz3_step(&s3, &c3, adc_bad_bad, &o3));
    assert(o3.protective_100 && o3.fault_both);
    uint16_t adc_50_bad[2] = {1081, 0};
    assert(tz3_step(&s3, &c3, adc_50_bad, &o3) && o3.protective_100);
    assert(tz3_step(&s3, &c3, adc_50_bad, &o3));
    assert(!o3.protective_100 && o3.degraded && o3.control_temp_x10 == 500);
    assert(o3.sensor_fault[1] && !o3.fault_both);

    /* Скачок хутчэй дапушчальнага адхіляецца як дрэнны замер. */
    tz3_cfg_t c3_jump = c3; c3_jump.max_jump_x10 = 100;
    tz3_init(&s3);
    uint16_t adc_50_50[2] = {1081, 1081};
    assert(tz3_step(&s3, &c3_jump, adc_50_50, &o3));
    uint16_t adc_70_50[2] = {613, 1081};
    assert(tz3_step(&s3, &c3_jump, adc_70_50, &o3));
    assert(o3.degraded && o3.control_temp_x10 == 500);
    assert(o3.sensor_temp_x10[0] == 500); /* EMA скачкам не сдвінута */
    uint16_t adc_60_50[2] = {815, 1081}; /* роўна дапушчальныя +10 C */
    assert(tz3_step(&s3, &c3_jump, adc_60_50, &o3));
    assert(!o3.degraded && o3.control_temp_x10 == 550);

    puts("thermo logic tests: OK");
    return 0;
}
