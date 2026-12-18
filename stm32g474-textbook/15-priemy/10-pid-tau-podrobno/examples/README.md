# Прыклады падрабязнага PID/ТАК

← [PID і ТАК падрабязна](../README.md)

Тут код раздзела 10: чыстая логіка без HAL і глобальных станаў,
збіраецца і тэсціруецца на звычайным камп'ютаре. Што ўнутры
`pid_tau_logic.h/.c`, па раздзелах:

- формы PID parallel/ISA/series і перашчёты з праверкай умоў;
- дыскрэтны PID: anti-windup back-calculation/conditional/clamp,
  derivative on measurement з Tustin-фільтрам, setpoint weighting b/c,
  мёртвая зона памылкі, bias/feedforward аддзіціўно, bumpless;
- рампа задання ўверх/уніз;
- FOPDT-мадэль з чыстай затрымкай кальцавым буферам, ZOH;
- ідэнтыфікацыя FOPDT па step-логу з флагам нявызначанасці;
- Smith predictor з кантролем разыходжання мадэлі;
- feedforward статычны і lead-lag, gain scheduling інтэрпаляцыей;
- каскад з межамі задання ўнутранага контура, split-range;
- медыяна 3/5, скалярны Kalman;
- autotune правілы Ziegler-Nichols/Tyreus-Luyben і SIMC PI па мадэлі;
- запасы ўстойчывасці ISA PID + FOPDT, метрыкі лога IAE/ISE/пералёт/
  устаноўленне/насычэнне/перасечення нуля.

Праверка:

```sh
gcc -std=c11 -Wall -Wextra -Werror pid_tau_logic.c test_pid_tau_logic.c -lm -o /tmp/test_pid_tau
/tmp/test_pid_tau
```

Ожыдаемы вывод: `pid_tau_logic tests OK`.

Бяспечны рэлейны опыт autotune з лімітамі/адменай і праектная логіка
тэрмакантролера застаюцца ў прыкладах ТЗ-10 і ТЗ-4, тут не дублююцца.
Тут толькі правілы перашчёта каэфіцыентаў — сам опыт з ваганнямі
жывога аб'екта без лімітаў і адмены не запускаюць. Апаратнай праверкі
прыкладаў не было; ліковыя параметры тэстаў навучальныя.

Сімулятор і разбор лога: `pid_sim.py` — FOPDT з ambient offset,
затрымкай, шумам/выкідамі і фільтрамі вымярэння; варыянты PID
(P, PI SIMC, PID TL/ZN, anti-windup супраць none, feedforward);
рэлейны autotune на мадэлі з праверочным пускам; CSV-лог і аналізатор
метрык/сімптомаў. Толькі стандартная бібліоцека Python 3.

```sh
python3 pid_sim.py --scenario compare
python3 pid_sim.py --scenario autotune
python3 pid_sim.py --analyze sample_log.csv
python3 -m unittest -v test_pid_sim.py
```

Прыклад: `sample_log.csv` (налада без anti-windup) і
`sample_log_analysis.txt` з выводам разбора. Раздзел:
[07. Сімулятор і разбор лога](../07-simulyator-i-razbor-loga.md).
