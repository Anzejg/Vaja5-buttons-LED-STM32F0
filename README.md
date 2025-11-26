SLIKA PINOUT:
<img width="903" height="672" alt="image" src="https://github.com/user-attachments/assets/a440d1e4-e665-48ba-8511-183c622462b7" />

ODGOVORI NA VPRAŠANJA:
2.

b)
T1= PB10

T2= PB11

T3= PB12

T4= PB13

T5= PB14

T6= PB15

zelena LED= PC9

modra LED= PC8


KOMENTAR: Vaja deluje kot je potrebno LED luči se prižigajo kot je potrebno ob pritisku na tipke. Pritisk na tipko 1 utripa zelena led z frekvenco 2Hz in prizge se 5 krat. S pritiskom na tipko 2 deluje modra led kot pri tipki 1 zelena led. S pritiskom na tipko 3 izmenično utripata zelena in modra led 5 krat s frekvenco 1Hz. S pritiskom na tipko 4 prikažemo SOS z morsejevo abecedo modra led ko vtripne prikaže začetek in konec te abecede zelena  led pa vtripne 10 krat s premori ki prikazujejo SOS v morsejevi abecedi. S pritiskom na tipko 5 začne zelena led utripati s frekvenco 1 Hz in se po dvakrat povečuje do frekvence 1000Hz. Pritisk na tipko 6 pa vtripata modra in zelena led izmenično začneta z utripanjem z frekvenco 1000Hz in se po dvakrat zmanšuje vse do frekvence 1 Hz. V kodi je bilo potrebno dodati še metode delay in toggle iz HAL knjižnice v katere sva morala tudi vpisati naslove najinih izhodov za tipke in ledice. Za to sva si pomagala z Vajo0a in z video posnetkom te vaje. Pri pisanju kode sva imela nekaj težav z errori ker sva napačno določila imena pinov za led ampak ko sva ugotovila napako sva jo odpravila in je koda delovala brez errorjev.
