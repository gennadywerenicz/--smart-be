# Софт для працы з МК пад Debian 12

Правераны спіс: што ставіцца з apt, што ставіцца ўручную і што
гуртку не патрэбна. Нейтральны вучэбны матэрыял, без абяцанняў.

## 1. Мінімальны набор на слабы камп'ютар гуртка

Ставіць першым, гэтага хапае для пунктаў 0-3 праграмы:

```bash
sudo apt install git build-essential make cmake ninja-build \
  gcc-arm-none-eabi binutils-arm-none-eabi gdb-multiarch \
  openocd stlink-tools dfu-util picocom tio can-utils \
  python3 python3-venv pipx mc htop
```

Плюс адзін рэдактар: VS Code або VSCodium (гл. раздзел 4) і, калі
даступны, STM32CubeIDE. Усё астатняе — па меры патрэбы.

## 2. Што рэальна ёсць у apt Debian 12

| Пакет | Што робіць | Заўвага |
|---|---|---|
| `git` | версіі кода | лакальна працуе без сеткі |
| `build-essential`, `make`, `cmake`, `ninja-build` | зборка | |
| `gcc-arm-none-eabi` | кампілятар STM32 | у Debian 12 версія 12.2, старая, але рабочая; цягне `libnewlib-arm-none-eabi` |
| `binutils-arm-none-eabi` | памер, дызасэмблер, objcopy | |
| `gdb-multiarch` | адладчык | звычайнага `gdb` для ARM мала |
| `openocd` | прашыўка/адладка ST-Link, J-Link | у Debian 12 версія 0.12, G474 падтрымлівае |
| `stlink-tools` | `st-flash`, `st-info` | хуткі шлях без OpenOCD |
| `dfu-util` | прашыўка па USB DFU | убудаваны bootloader STM32 |
| `picocom`, `tio`, `minicom`, `screen`, `putty` | тэрміналы UART | для гуртка `tio` або `picocom`, minicom складаней |
| `can-utils` | `candump`, `cansend`, `canplayer` | патрэбны адаптар SocketCAN, сама плата Nucleo CAN у камп'ютар не аддае |
| `wireshark` | пакеты, у тым ліку SocketCAN | правы захопу — група `wireshark` |
| `pulseview`, `sigrok-cli` | лагічны аналізатар | сумленны шлях для танных FX2-аналізатараў |
| `kicad` | схемы і платы | у Debian 12 версія 6.0, старая, файлы навей могуць не адкрыцца |
| `freecad`, `openscad` | корпусы, 3D | FreeCAD цяжкі для слабага кампа |
| `prusa-slicer` | друк | `cura` у Debian 12 няма |
| `libreoffice`, `doxygen` | дакументы | |
| `python3`, `python3-venv`, `pipx` | скрыпты і графікі | гл. раздзел 6 |
| `mc`, `htop`, `vim`, `nano` | дробязі | |

Каманды тэрміналаў:

```bash
tio /dev/ttyACM0 -b 115200        # выхад Ctrl+T, q
picocom -b 115200 /dev/ttyACM0     # выхад Ctrl+A, Ctrl+X
```

## 3. Чаго ў apt няма: ставіцца ўручную

- **STM32CubeIDE, CubeMX, CubeProgrammer, CubeMonitor, Motor Control
  Workbench / Motor Pilot** — толькі з сайта ST, спампоўванне пасля
  рэгістрацыі, ліцэнзія ST, не свабодны софт. Даступнасць з РБ не
  гарантавана: вядучы загадзя трымае афлайн-копіі ўсталявальнікаў і
  правярае, што яны ставяцца без сеткі. CubeMX як асобная праграма
  паступова згортваецца на карысць CubeIDE, разлічваць на вечную
  асобную версію не варта.
- **VS Code** — рэпазіторый Microsoft, не apt Debian. Альтэрнатыва
  **VSCodium** — тая ж аснова без тэлеметрыі Microsoft, але таксама свой
  рэпазіторый, і частка пашырэнняў з маркета Microsoft туды не ставіцца
  па ліцэнзіі; Cortex-Debug у Open VSX ёсць.
- **CLion** — камерцыйная IDE JetBrains. Ёсць бясплатнае выкарыстанне
  для некамерцыйных мэтаў, але гэта не «бясплатна для студэнтаў» без
  умоў, і даступнасць/аплата з РБ — асобнае пытанне. Гуртку не
  патрэбна, VS Code/VSCodium і CubeIDE закрываюць усё.
- **Saleae Logic** — фірменная праграма пад фірменныя аналізатары.
  Танныя клоны на FX2 з ёй працуюць на птушыных правах і могуць
  адваліцца з абнаўленнем. Сумленны і стабільны шлях для клона —
  PulseView + sigrok, прашыўка fx2lafw.
- **SavvyCAN, Cangaroo** — у apt няма, збіраюцца са зыходнікаў, патрэбны Qt.
  Ставіць толькі на камп вядучага, не кожнаму вучню. Для логаў
  хапае can-utils і Python.
- **Modbus Poll** — платная праграма пад Windows, у спіс для Debian
  не ўваходзіць. **QModMaster** — стары праект, у Debian 12 пакета няма,
  збіраць самому. Практычней: Python + pymodbus у venv або свой
  логер. Пакет `qmodbus` у Debian ёсць, але гэта іншая праграма.
- **draw.io** — анлайн-сэрвіс; афлайн ёсць desktop-версія з GitHub,
  у apt няма. Для блок-схем хапае паперы і LibreOffice Draw.
- **Obsidian** — бясплатны для асабістага выкарыстання, але не адкрыты;
  у apt няма. Альтэрнатывы з apt: тэкставыя файлы і git, `zim`,
  `joplin` (таксама не ў apt). Сшытак гуртка — проста папка .md у git.
- **Gitea** — праект падзяліўся, жывы форк называецца **Forgejo**.
  Свой сервер гуртку звычайна не патрэбны: лакальны git у кожнага і
  агульная флэшка/папка закрываюць задачу без адміністравання.
- **Audacity як асцылограф** — хак са зыходніка прыбраць: гукавая
  карта не мерае пастаянку, лёгка спаліць уваход. Для сігналаў —
  аналізатар і асцылограф.

## 4. Тулчэйн: apt або афіцыйны Arm

- `gcc-arm-none-eabi` з Debian 12 — версія 12.2. Для G474 і гуртка
  хапае. Плюс: ставіцца адной камандай і працуе афлайн з
  лакальнага люстэрка.
- Афіцыйны Arm GNU Toolchain навей (13/14), спампоўваецца tarball з
  сайта Arm без рэгістрацыі. Патрэбны, калі праект патрабуе свежы
  кампілятар. Трымаць адну версію на ўвесь гурток і запісваць яе ў
  README праекта, інакш «у мяне збіраецца, у цябе не».
- OpenOCD з apt 0.12 G474 ведае. Калі плата новая і OpenOCD яе не
  бачыць — спачатку `st-info` з stlink-tools, потым ужо думаць пра
  свежы OpenOCD са зыходнікаў.

## 5. Правы доступу: udev і групы

Без гэтага плата бачная толькі ад root, класічная страта гадзіны.

```bash
sudo usermod -aG dialout,plugdev $USER   # UART і USB-прылады
# выйсці і зайсці нанова, праверыць: id
```

- Пакеты `openocd` і `stlink-tools` самі кладуць udev-правілы для
  ST-Link. Калі ставілі OpenOCD ўручную — правілы капіраваць самому.
- Для лагічнага аналізатара FX2 правілы ставіць пакет sigrok
  (`libsigrok`); калі аналізатар не бачны без root — праверыць
  `/etc/udev/rules.d/` і групу `plugdev`.
- USB CDC платы — `/dev/ttyACM0`, доступ дае група `dialout`.
- Wireshark без root — група `wireshark`, ставіцца пры ўсталяванні
  пакета, пытанне debconf не прапускаць моўчкі.

## 6. Python у Debian 12

Сістэмны Python пазначаны externally-managed: `pip install` у сістэму
забаронены і правільна. Шляхі:

```bash
python3 -m venv .venv && . .venv/bin/activate   # асяроддзе праекта
pipx install <утыліта>                          # асобная ўтыліта
sudo apt install python3-matplotlib python3-serial  # што ёсць у apt
```

Графікі логаў: `python3-matplotlib` з apt, без pip увогуле.

## 7. Афлайн: вёска без інтэрнэту

- Вядучы адзін раз, дзе ёсць сетка, робіць лакальнае люстэрка патрэбных
  пакетаў: `apt-get install --download-only <спіс>` і капіруе
  `/var/cache/apt/archives/*.deb`, альбо падымае `apt-mirror`/
  `approx` на адным кампе гуртка. На месцы: `sudo apt install ./*.deb`
  або лакальны рэпазіторый праз `dpkg-scanpackages`.
- Асобна на флэшцы: усталявальнікі CubeIDE/CubeProgrammer, VS Code або
  VSCodium (.deb), даташыты і RM0440, праграма гуртка і правілы G474.
- Праверыць афлайн-усталяванне дома на чыстай віртуалцы да выезду, а не
  на месцы перад дзецьмі.
- Рэзервовыя копіі: праекты вучняў — git; вобраз настроенага кампа
  гуртка — Clonezilla або проста спіс пакетаў
  `dpkg --get-selections > packages.txt` плюс папка ўсталявальнікаў.

## 8. Праверка версій адной камандай

```bash
git --version; arm-none-eabi-gcc --version | head -1; \
openocd --version 2>&1 | head -1; st-info --version; \
python3 --version; tio --version; candump -h 2>&1 | head -1
```

## 9. Што не ставіць дзецям

- Усё адразу з поўнага спісу: слабы камп утоне, вучань заблытаецца.
- CLion, FreeCAD, SavvyCAN са зыходнікаў, свой Gitea/Forgejo сервер —
  гэта інструменты вядучага, а не першага года.
- Праграмы, што патрабуюць рэгістрацыі і акаўнтаў, як абавязковыя:
  акаўнт — не ўмова вучобы.

## 10. Поўны набор вядучага

Мінімальны набор плюс: `kicad`, `pulseview`, `sigrok-cli`,
`wireshark`, `python3-matplotlib`, `python3-serial`, `doxygen`,
`libreoffice`, CubeIDE/CubeProgrammer афлайн, SavvyCAN сабраны,
KiCad навей з backports пры неабходнасці (праверыць сумяшчальнасць
файлаў з тым, што ў вучняў).

## Выпраўленні зыходніка

1. «Усё бясплатнае, акрамя CLion» — няверна: софт ST і Saleae Logic
   прапрыетарны з рэгістрацыяй, VS Code — рэпазіторый Microsoft,
   Modbus Poll платны і пад Windows.
2. Saleae Logic для клонаў за 500 рублёў — несумленны і крохкі шлях,
   правільна PulseView/sigrok.
3. Audacity замест асцылографа — прыбраць.
4. Gitea — жывы форк Forgejo, і сервер гуртку звычайна не патрэбны.
5. `pip install` у сістэму ў Debian 12 забаронены, патрэбны venv/pipx/apt.
6. Не было udev-правілаў і груп dialout/plugdev — без іх плата не
   бачная звычайнаму карыстальніку.
7. Версіі ў Debian 12 старыя: gcc-arm 12.2, KiCad 6.0, OpenOCD 0.12 —
   гэта трэба ведаць і трымаць адну версію на гурток.
8. Cura ў Debian 12 няма, ёсць prusa-slicer. QModMaster і SavvyCAN
   у apt няма. draw.io і Obsidian у apt няма.
9. can-utils без адаптара SocketCAN CAN машыны не паслухае.
10. Не было мінімальнага набору, афлайн-варыянту і праверкі версій.
