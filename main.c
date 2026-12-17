/*
 * MinerCraft PSP  -  PSP / PSP Go icin voxel madencilik oyunu (PSPSDK / pspgu)
 *
 * KONTROLLER
 *   Analog              : yuru
 *   Ucgen/X/Kare/Daire  : bakis (yukari / asagi / sola / saga)
 *   START               : zipla (suda yuz). Cift basinca ucus (yaratici modda; Kara Seytan yenilince hayatta kalmada da)
 *   SELECT x2 (cift tik): menu ac / kapat
 *   SELECT basili + KARE: eldeki esyayi at
 *   SELECT basili + UCGEN: envanter ac / kapat
 *   L                   : blok koy / yemek ye / etkilesim (calisma masasi, ocak, yatak, makas)
 *   R                   : kir / saldir (basili tut)
 *   Analog ileri 2 kez  : kos (ileriyi birakinca durur)
 *   D-Pad Sol/Sag       : hotbar sec        D-Pad Yukari: kosu ac / kapat
 *   D-Pad Asagi         : comel ac / kapat (kenardan dusmez) / ucarken basili tut: alcal
 *   Envanterde KARE     : yigini ikiye bol (yaratici paletinde KARE / UCGEN: alttaki barda sola / saga, YUKARI / ASAGI: paleti kaydir)
 *   Envanterde SELECT + KARE : imlecin ustundeki esyayi at
 *   Hayatta kalma: agac kir -> tahta -> cubuk -> kazma/balta/kurek/kilic (envanter > URETIM)
 *   Comelirken L        : etkilesim yerine blok koyar
 *   Cakmak (demir kulce + cakmak tasi): L ile TNT yak / ates cikar. Ates tahtayi ve yapragi yakar.
 *   Makas (2 demir kulce): L ile koyun kirp, R ile yaprak topla
 *   Yatak (3 yun + 3 tahta): gece uyu; yeniden dogma noktasi olur
 *   Calisma masasi (4 tahta) ve ocak (8 kirma tas) yakininda uretim / eritme yapilir.
 *   Sandik (8 tahta) ve kapi (6 tahta): L ile ac / kapat. Sandikta X: yigini, KARE: 1 tane aktar.
 *   Tarim: capa (2 tahta + 2 cubuk) ile L tarla acar, tohum / havuc L ile ekilir. 4 blok
 *   icinde su varsa tarla islanir ve ekin hizli buyur. 3 bugday = ekmek.
 *   Kova: L ile su kaynagi al / dok. Su akar, kum ve cakil yavasca duser.
 *   Merdiven: 6 tahta -> 4 tahta merdiven, 6 kirma tas -> 4 tas merdiven (calisma masasi). Bakis yonune dogru yukselir; kolayca ustune yurunur.
 *   AYDINLIK DUNYA: ~%75 su, kuzeyde portalin dagi (~%3-4), bir suru ada; adalarda merdivenli catili koyler, bugday + havuc tarlalari.
 *
 * KARANLIK DUNYA
 *   Magara kapisi kuzey kenardaki dagin onunde (tam ortada ya da kosede) durur. Dag yalnizca kapinin
 *   bulundugu kuzey kenarda yukselir; dunyanin geri kalani aciktir. Ayrica sayili bagimsiz tepeler
 *   rastgele yerlere (kiyi yarimadalari dahil) yukselir. Dogma noktasinin yakininda kirik bir portal harabesi vardir.
 *   ANAHTAR CEKIRDEGI (4 elmas + 6 obsidyen, calisma masasinda uretilir) kapinin onundeki tasa
 *   L ile konur (ya da yere atilir) -> muhur cozulur, icerideki kara portala gir.
 *
 * DUNYA (192x192)
 *   Dogal kiyilar: koylar, yarimadalar, duzensiz goller ve kivrilan akarsular; kopuk ada yoktur,
 *   kara tek parcadir. Kiyida egimli kumsal (genisligi degisir), cakil seritleri ve sig raf.
 *   Kuzey kenarda dag duvari, guneydogu kosede col.
 *   Eski (128x128) kayitlar yeni boyutla uyumsuzdur; yeni dunya baslatilir.
 *
 * KARA SHEERHA (KARANLIK DUNYA BOSS'U)
 *   Karanlik dunyada, kapidan yaklasik 60 blok guneyde duz bir arena vardir; ortasinda dev kara
 *   tank tekerlekli kaplumbaga UYUR (kubbe seklinde, uyurken horlar). Arenanin yakininda ses cikarirsan
 *   (yurumek, kosmak, ziplamak, blok koymak / kirmak) uyanir. Comelerek yurursen sesin duyulmaz.
 *   Uyaniktayken yalnizca yuksek sesler (ziplama, blok koyma/kirma, kosma) onu cekir: o zaman isik
 *   hizinda onunde belirir ve SADECE BAKAR. Hic kimildamazsan ilgisini kaybedip gider; kimildarsan
 *   (hareket, ziplama, blok, vurus) kukrer, arena aydinlanir ve savas baslar.
 *   Yetenekler: agizdan LAZER (blok arkasina sigin, lazer bloklari eritir) ve uzerine SARJLI HUCUM
 *   (yoldaki bloklari ezer; hucum sonrasi yorulur, o an daha cok hasar alir). Canin yarisinda hizlanir.
 *   Yenince arenanin ortasinda portal acilir; girince yeryuzune donersin. Savasta R ile vur, TNT de ise yarar.
 *
 * FINAL: PORTAL CEKIRDEGI, DUNYANIN YIKILISI, VOID VE KARA SEYTAN
 *   Kara Sheerha yenilince arenanin ortasinda eve donus portali acilir. Portala ANAHTAR CEKIRDEGI atarsan
 *   (SELECT + KARE ile esyayi at): 1. cekirdek -> ekran sallanir, portal bozulur (parazit yapar, hala girilebilir).
 *   2. cekirdek -> portal patlar, ekran sallanir, dunya KENARLARDAN baslayarak merkeze dogru yok olur (sonunda ortada kacacak yer kalmaz),
 *   asagi dusersin ve VOID boyutuna gecersin: bos uzayda yuzen, parca parca adalar (karanlik dunya geri gelmez).
 *   VOID karanlik bir atmosfere sahiptir (koyu mor gok, los isik) ama SIS YOKTUR: adalar uzaktan secilir.
 *   Inince carpma efekti olur (sarsinti, ses) ama HASAR YOKTUR.
 *   VOID'de kisa bir sure sonra KARA SEYTAN (yalnizca dev bir kafa ve iki el) yukselir. Elleri sana YAVASCA uzanir:
 *   hedef halkasi seni GECIKMELI takip eder, kosarak kacabilirsin; yere inen el adayi parcalar ve 3 sn yerde yatar.
 *   Yerde yatan ele R ile vur (avucundaki parlayan nokta zayif nokta; TNT de ise yarar): ekranin ustunde CAN BARI vardir.
 *   Eller havadayken de vurulabilir ama yarim hasar verir. Can bitince Seytan yenilir: UCMA GUCU ve DUNYA CEKIRDEGI (odul esyasi) kazanirsin; VOID'de kalirsin (asagi atlarsan OLURSUN, asagiya bak).
 *   GORUNUM: Seytan kapkara, MUTSUZ (sarkik) kocaman acik agiz ve buyuk cene, iki kucucuk goz ve bir cift el.
 *   KAFA SALDIRISI (uyari yazisi yok): kafa sarj olur (enerji toplar, gozler yanip soner), sonra ANI ve cok hizli sana
 *   dogru firlar. Yaklasirken R basili tutup nisan alirsan kafa geri sarsilir ve 2 sn sersemler: vurma firsati.
 *   Savusturamazsan seni AGZINDA TUTAR: hareket edemezsin, yavas yavas sindirilir ve canin gider (sindirim zamanla hizlanir).
 *   Agizdayken R ile yeterince (6 vurus) vurursan seni tukurur ve kafa sersemler; yetmezse sindirilirsin.
 *   (Yaratici modda olunmez, ~9 sn sonra birakir.)
 *   Kara Seytan YENILMEDEN VOID'de asagi atlarsan (ada kenarindan dusersen ya da ucarken dibe inersen) OLMEZSIN: dogrudan
 *   yeryuzune donersin ve magara kapisinin onunda dogarsin. Kara Seytan YENILDIKTEN SONRA asagi atlarsan (YARATICI MODDA
 *   BILE) OLURSUN: ekranda OLDUN! cikar, X ile YERYUZUNDE yeniden dogarsin (yatak varsa yatakta, yoksa dogma noktasinda);
 *   envanter ve DUNYA CEKIRDEGI cebinde kalir. Karanlik dunya yikilirken dibe dustugunde 2 saniye sonra VOID'e isinlanirsin.
 *
 * SON: YILLAR AKAR, CEKIRDEK CURUR, KARA SEYTAN OLURSUN (OYUN BITER) YA DA AYDINLIK DUNYA
 *   Kara Seytan yenilince DUNYA CEKIRDEGI cebindeyken 20 sn beklersen zaman hizlanir; ekranda yil sayaci 10000'e akar:
 *   adalarin altlari obsidyene donusur ve yukari dogru yayilir, yakin adalar obsidyen boyunlarla birlesir, ustler kararir,
 *   obsidyen kuleler yukselir, kucuk kayalar yok olur: yer tamamen baska bir yere donusur.
 *   Sonra DUNYA CEKIRDEGI senden cikar, ortada havada asili kalir ve CURUR (yesil -> kahverengi -> gri). Kuruyunca
 *   cekirdek sarj olur, ondan bir ISIN cikip sana carpar, KARA SEYTAN'a donusursun ve OYUN BITER (X: ana menu).
 *   Cekirdek senden ayrildiktan sonra artik kacis yoktur; kacmak icin ondan ONCE (bekleme ya da yillar akarken)
 *   VOID'de asagi atla (olursun, yeryuzunde yeniden dogarsin), cekirdek cebinde kalir.
 *   Yeryuzunde kapinin onune gidip cekirdegi KARANLIK DUNYA PORTALINA (magara kapisinin icine) atarsan
 *   (SELECT + KARE ile esyayi at) portalin rengi SARIYA doner (~4 sn parlar ve titrer), sonra PATLAR (beyaz isik, sarsinti,
 *   sari kivilcimlar ve sok dalgasi). Bu Kara Seytan / Kara Sheerha yenilmeden de calisir (DUNYA CEKIRDEGI cebinde olsun yeter).
 *   Portal OLDUGU YERDE kalir (yeryuzu degismez, sari renkte parlar); yalnizca karanlik dunya (ya da VOID) yok olur ve yerine
 *   AYDINLIK DUNYA gelir: hep gunduz, cok sayida adadan olusan (~%60 su) bir takimada; adalarda sulama kanalli tarlalar,
 *   olgun bugday ve havuc, koyun / domuz; boss ve arena yoktur.
 *   Magaradaki portaldan yeryuzu <-> aydinlik dunya arasinda istedigin kadar gidip gelebilirsin (aydinlik dunyada da ayni
 *   yerde, ayni sari portal durur). Zaman akarken ve portal sararirken oyun kaydedilemez.
 *
 * ZIGHER BOYUTU
 *   Obsidyenden en az 2 genis x 3 yuksek (cerceve 4x5) bir portal cercevesi yap, icini cakmakla
 *   (ya da herhangi bir atesle) yak -> mor portal acilir. Icinden gecince Zigher boyutuna ulasirsin.
 *   Cercevenin bir blogunu kirarsan portal soner. Kirik portal harabesi 3 obsidyenle onarilabilir.
 *   Zigher'de LAV golleri (yakar, yavaslatir; icinde esyalar yanar) ve lav kiyilarinda OBSIDYEN kabuk, sivri obsidyen kayalar,
 *   netherrack icinde obsidyen damarlari ve lav cepleri vardir. Su lava degince lav OBSIDYENE donusur (su kovasi!).
 *   Dokular ve envanter ikonlari program acilirken kodla uretilir (ek dosya gerekmez)
 *
 * OBSIDYEN VE YERALTI
 *   Yeryuzunde derin taslarda (y < 18) obsidyen damarlari ve derin magaralarda lav gollerinin kenarinda obsidyen kabuk bulunur.
 *   Obsidyen artik DEMIR kazmayla (5 sn yerine ~1 sn) kirilir. Yeralti odalari: tas oda, ortada CANAVAR KAFESI (yaklasinca
 *   zombi uretir; kirmak icin tas kazma), 2 sandik (ganimet) ve kitaplik; cogu magaraya acilan bir tunelle baglidir.
 *   (Yeni bir dunya baslatilmasi gerekir; eski kayitlarda bu yapilar yoktur.)
 *
 * COL DUNYASI YAPILARI VE KUM DINOZORU
 *   Col dunyasinda yapilar rastgele ve birbirinden uzak yerlere kurulur: TAPINAK (ucgen catili) 2-5, KOPEK 1, KEDI 1, KILIC 2-4,
 *   diger heykeller (dinozor iskeleti, bas, kol, yatik dev heykel, sutunlar) her biri 2-4, ev 3-5.
 *   Her dinozor iskeletinin kaburgalari arasinda bir SANDIK durur. Sandigi acmaya calisinca geriye firlatilirsin; kemikler kumla
 *   birlesip ayaga kalkar ve ciglik atar (KUM DINOZORU). Saldirilari: KUYRUK (sirtini donup yerde savurur), AGIZ (yakindaki heykel,
 *   ev catisi, kedi / kopek gibi yapilara kosup isirir, parcayi koparir ve uzerine firlatir), ZIPLAMA (uzerine ziplar, inince sok dalgasi).
 *   Gogsunun ortasindaki karanlik BOSLUGA ok isabet ederse hasar 1.6 kat olur. Yenilince kuma doner ve ayni yerde odul sandigi kalir.
 *   Savas bitmeden olursan / boyuttan cikarsan / kayit alirsan kemikler ve sandik geri gelir. (Yeni col dunyasi gerekir.)
 *   Odul sandiginda 2-3 DINOZOR TAS AGI (orumcek agiyla kapli tas) bulunur: 2 tas agi + 1 cubuk (calisma masasi) = KEMIK KILICI (demir kilici gucunde).
 *   Kemik kilicinin NORMAL vurusu yaratiklari yavaslatir (~3.5 sn). R'ye kisa sure (~0.4 sn) basili tutup birakinca karsina 3 KEMIK firlatir
 *   (ekranda sarj cubugu; kisa basip birakirsan normal vurus). Kemik kilici ile blok kirilmaz.
 *
 * DAG BOLGESI (haritanin kuzeye devami)
 *   Yeryuzunun kuzeyindeki dag duvarinin tepesinde sinira (kuzey kenar) yaklasinca harita kesintisiz devam eder: bu bir boyut degil, ayni
 *   dag siralarinin surdugu ek bir alandir (iki harita 4 satir ortak, gecis gorunmez). Burada daha yuksek dag siralari, kar, BUZ blogu
 *   (buzullar, donmus goller), ladin vadisi, KECILER ve bir BUZ MAGARASI (yamactan girilen, asagi inen tunel; sarkitli salon; altinda Yeti arenasi) vardir.
 *   Magara salonuna girince zemin COKER (yumusak inis), altinda buyuk bir arena vardir: karanli odanin duvari patlar ve YETI cikar
 *   (sopa savurma, yere vurup tavandan sarkit dusurme, telefonla kardan adam cagirma, sopayi bumerang gibi atma; faz 2'de daha fazla).
 *   Yenilince odul sandigi + cikis icin donen buz merdiveni olusur.
 *   Guney kenara (ortak seride) donunce yeryuzune gecilir. Dag bolgesinde olursan yeryuzunde dogarsin. Kayit dosyasina dag bolgesi de yazilir.
 *
 * PERFORMANS
 *   Dunya 16x16x16 bolumlere ayrilir. Yalnizca kameranin gordugu bolumler cizilir ve
 *   mesh'i uretilir; bakilmayan bolumler 1.5 saniye sonra bellekten silinir.
 *   Uzaktaki otlar cizilmez, 48 bloktan uzaktaki yaratiklar bekletilir.
 */
#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspctrl.h>
#include <pspgu.h>
#include <pspgum.h>
#include <pspiofilemgr.h>
#include <pspnet.h>
#include <pspnet_adhoc.h>
#include <pspnet_adhocctl.h>
#include <pspwlan.h>
#include <psputility.h>
#include <stddef.h>
#include <psppower.h>
#include <pspaudio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <malloc.h>

PSP_MODULE_INFO("MinerCraft", 0, 4, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);
PSP_HEAP_SIZE_KB(-1024); /* 1 MB haric tum bos bellek */

/* 0 yapilirsa donanim arka yuz elemesi kapanir */
#define MC_BACKFACE_CULL 1

#define SCR_W 480
#define SCR_H 272
#define BUF_W 512
#define WX 192
#define WY 64
#define WZ 192
#define CS 16
#define NCX (WX / CS)
#define NCZ (WZ / CS)
#define SEA 24
#define RIM_W 18 /* kuzey dag duvarinin genisligi */
#define PI 3.14159265f
#define RGBA(r,g,b,a) (((u32)(a)<<24)|((u32)(b)<<16)|((u32)(g)<<8)|(u32)(r))
#define IDX(x,y,z) ((y)*WX*WZ + (z)*WX + (x))
#define VT3 (GU_TEXTURE_32BITF|GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_3D)

/* ---------------- callbacks ---------------- */
static int exit_callback(int a, int b, void *c) { sceKernelExitGame(); return 0; }
static int callback_thread(SceSize args, void *argp) {
    int id = sceKernelCreateCallback("Exit Callback", exit_callback, NULL);
    sceKernelRegisterExitCallback(id);
    sceKernelSleepThreadCB();
    return 0;
}
static void setup_callbacks(void) {
    int t = sceKernelCreateThread("update_thread", callback_thread, 0x11, 0xFA0, 0, 0);
    if (t >= 0) sceKernelStartThread(t, 0, 0);
}

/* ---------------- GU ---------------- */
static unsigned int __attribute__((aligned(16))) list[262144];

static void init_gu(void) {
    sceGuInit();
    sceGuStart(GU_DIRECT, list);
    sceGuDrawBuffer(GU_PSM_8888, (void *)0, BUF_W);
    sceGuDispBuffer(SCR_W, SCR_H, (void *)0x88000, BUF_W);
    sceGuDepthBuffer((void *)0x110000, BUF_W);
    sceGuOffset(2048 - (SCR_W / 2), 2048 - (SCR_H / 2));
    sceGuViewport(2048, 2048, SCR_W, SCR_H);
    sceGuDepthRange(65535, 0);
    sceGuScissor(0, 0, SCR_W, SCR_H);
    sceGuEnable(GU_SCISSOR_TEST);
    sceGuDepthFunc(GU_GEQUAL);
    sceGuEnable(GU_DEPTH_TEST);
    sceGuFrontFace(GU_CW);
    sceGuShadeModel(GU_SMOOTH);
    sceGuEnable(GU_CLIP_PLANES);
    sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
    sceGuFinish();
    sceGuSync(0, 0);
    sceDisplayWaitVblankStart();
    sceGuDisplay(GU_TRUE);
}

/* ---------------- 2D cizim + yazi tipi (3x5) ---------------- */
typedef struct { u32 c; short x, y, z, pad; } V2;
typedef struct { float u, v; u32 c; float x, y, z; } V3;
typedef struct { float u, v; u32 c; short x, y, z, pad; } V2T;
#define MAXR 6000
static V2 rb[MAXR * 2];
static int rn;

static void flush2d(void) {
    if (!rn) return;
    V2 *m = sceGuGetMemory(rn * 2 * sizeof(V2));
    memcpy(m, rb, rn * 2 * sizeof(V2));
    sceGuDrawArray(GU_SPRITES, GU_COLOR_8888 | GU_VERTEX_16BIT | GU_TRANSFORM_2D, rn * 2, 0, m);
    rn = 0;
}
static void rect(int x, int y, int w, int h, u32 c) {
    if (rn >= MAXR) flush2d();
    V2 *a = &rb[rn * 2];
    a[0].c = c; a[0].x = x;     a[0].y = y;     a[0].z = 0; a[0].pad = 0;
    a[1].c = c; a[1].x = x + w; a[1].y = y + h; a[1].z = 0; a[1].pad = 0;
    rn++;
}

#define G(a,b,c,d,e) (((a)<<12)|((b)<<9)|((c)<<6)|((d)<<3)|(e))
static const char CHS[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ.:-+/!?%,()<>=";
static const unsigned short GL[50] = {
    G(7,5,5,5,7),G(2,6,2,2,7),G(7,1,7,4,7),G(7,1,7,1,7),G(5,5,7,1,1),
    G(7,4,7,1,7),G(7,4,7,5,7),G(7,1,1,1,1),G(7,5,7,5,7),G(7,5,7,1,7),
    G(2,5,7,5,5),G(6,5,6,5,6),G(7,4,4,4,7),G(6,5,5,5,6),G(7,4,6,4,7),
    G(7,4,6,4,4),G(7,4,5,5,7),G(5,5,7,5,5),G(7,2,2,2,7),G(1,1,1,5,2),
    G(5,5,6,5,5),G(4,4,4,4,7),G(5,7,7,5,5),G(7,5,5,5,5),G(2,5,5,5,2),
    G(6,5,6,4,4),G(2,5,5,7,3),G(6,5,6,5,5),G(3,4,2,1,6),G(7,2,2,2,2),
    G(5,5,5,5,7),G(5,5,5,5,2),G(5,5,7,7,5),G(5,5,2,5,5),G(5,5,2,2,2),
    G(7,1,2,4,7),
    G(0,0,0,0,2),G(0,2,0,2,0),G(0,0,7,0,0),G(0,2,7,2,0),G(1,1,2,4,4),
    G(2,2,2,0,2),G(6,1,2,0,2),G(5,1,2,4,5),G(0,0,0,2,4),G(1,2,2,2,1),
    G(4,2,2,2,4),G(1,2,4,2,1),G(4,2,1,2,4),G(0,7,0,7,0)
};
static void text(int x, int y, int s, u32 col, const char *t) {
    for (; *t; t++) {
        char c = *t;
        if (c >= 'a' && c <= 'z') c -= 32;
        const char *p = c ? strchr(CHS, c) : NULL;
        if (p) {
            unsigned short g = GL[p - CHS];
            for (int r = 0; r < 5; r++)
                for (int k = 0; k < 3; k++)
                    if ((g >> (14 - (r * 3 + k))) & 1) rect(x + k * s, y + r * s, s, s, col);
        }
        x += 4 * s;
    }
}
static void ptext(int x, int y, int s, u32 col, const char *t) {
    text(x + 1, y + 1, s, RGBA(0,0,0,200), t);
    text(x, y, s, col, t);
}
static int twidth(const char *t, int s) { return (int)strlen(t) * 4 * s; }
static void ctext(int cx, int y, int s, u32 col, const char *t) { ptext(cx - twidth(t, s) / 2, y, s, col, t); }

/* oyun adi icin 5x5 buyuk harfler (3x5 yazi tipinde M, H gibi gorunuyor) */
static void logo(int cx, int y, int s, u32 col) {
    static const u8 L[10][5] = {
        {17,27,21,17,17}, {14,4,4,4,14},   {17,25,21,19,17}, {31,16,30,16,31}, {30,17,30,18,17}, /* M I N E R */
        {15,16,16,16,15}, {30,17,30,18,17}, {14,17,31,17,17}, {31,16,30,16,16}, {31,4,4,4,4}     /* C R A F T */
    };
    int x = cx - (10 * 6 - 1) * s / 2, d = s / 2 + 1;
    for (int pass = 0; pass < 2; pass++)
        for (int c = 0; c < 10; c++)
            for (int r = 0; r < 5; r++)
                for (int k = 0; k < 5; k++)
                    if (L[c][r] & (16 >> k))
                        rect(x + (c * 6 + k) * s + (pass ? 0 : d), y + r * s + (pass ? 0 : d), s, s, pass ? col : RGBA(30, 22, 16, 230));
}

/* ---------------- yardimcilar ---------------- */
static float clampf(float v, float a, float b) { return v < a ? a : (v > b ? b : v); }
static u32 seed, rngs = 12345;
static u32 rnd(void) { rngs = rngs * 1664525u + 1013904223u; return rngs >> 8; }
static float rndf(void) { return (rnd() & 0xFFFF) / 65536.0f; }
static u32 hsh(int x, int y, int z) {
    u32 h = (u32)x * 374761393u + (u32)y * 668265263u + (u32)z * 2147483629u + seed * 1274126177u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return h ^ (h >> 16);
}
static float hf(int x, int y, int z) { return (hsh(x, y, z) & 0xFFFF) / 65535.0f; }
static float sm(float t) { return t * t * (3 - 2 * t); }
static float lerp(float a, float b, float t) { return a + (b - a) * t; }
static float vn2(float x, float z) {
    int ix = (int)floorf(x), iz = (int)floorf(z);
    float fx = sm(x - ix), fz = sm(z - iz);
    return lerp(lerp(hf(ix,0,iz), hf(ix+1,0,iz), fx), lerp(hf(ix,0,iz+1), hf(ix+1,0,iz+1), fx), fz);
}
static float fbm2(float x, float z) {
    float s = 0, a = 0.5f, n = 0;
    for (int i = 0; i < 4; i++) { s += vn2(x, z) * a; n += a; a *= 0.5f; x *= 2; z *= 2; }
    return s / n;
}
static float vn3(float x, float y, float z) {
    int ix = (int)floorf(x), iy = (int)floorf(y), iz = (int)floorf(z);
    float fx = sm(x - ix), fy = sm(y - iy), fz = sm(z - iz);
    float c00 = lerp(hf(ix,iy,iz),     hf(ix+1,iy,iz),     fx);
    float c10 = lerp(hf(ix,iy+1,iz),   hf(ix+1,iy+1,iz),   fx);
    float c01 = lerp(hf(ix,iy,iz+1),   hf(ix+1,iy,iz+1),   fx);
    float c11 = lerp(hf(ix,iy+1,iz+1), hf(ix+1,iy+1,iz+1), fx);
    return lerp(lerp(c00, c10, fy), lerp(c01, c11, fy), fz);
}

/* ---------------- ses efektleri: acilista kodla uretilir, ayri is parcaciginda karistirilir ---------------- */
enum { SN_STONE, SN_WOOD, SN_GRASS, SN_SAND, SN_GLASS, SN_CLOTH, SN_PLACE, SN_HURT, SN_HIT, SN_PICK, SN_EAT, SN_BURP,
       SN_BOOM, SN_FUSE, SN_BEEP, SN_BAA, SN_OINK, SN_GROAN, SN_SHEAR, SN_SPLASH, SN_IGNITE, SN_CLICK, SN_CRAFT,
       SN_BREAKTOOL, SN_SLEEP, SN_DOOR, SN_CHEST, SN_RUMBLE, SN_PORTAL, SN_TANK, SN_ROAR, SN_CHARGE, SN_LASER, SN_COUNT };
#define SRATE 22050
#define SNDMEM (SRATE * 20) /* tum efektlerin toplami ~18.7 sn; tek efekt en cok 2.9 sn (16.16 sayac) */
#define NVOICE 12
#define ASAMP 512
static short sndmem[SNDMEM];
static struct { int off, len; } snds[SN_COUNT];
typedef struct { volatile int on; const short *d; u32 pos, step, end; int vl, vr; } Voice;
static Voice voices[NVOICE];
static int sndVol = 4, audioCh = -1;
static short __attribute__((aligned(64))) abuf[2][ASAMP * 2];

/* ---- GERILIM MUZIGI: Kara Seytan icin kodla uretilir (ornek bellegi gerekmez) ----
 * alcak titresen drone (kucuk ikili uyumsuzluk + tritone), kalp atisi, ince tiz inilti, nefes gibi gurultu,
 * ve yavas inen frigyen 4'lu motif. mus_tgt: ses (0..1), mus_it: gerilim (0..1) */
static volatile float mus_tgt = 0, mus_it = 0;
static float mus_vol, mus_int, mus_ph[10], mus_beat, mus_nt = 9.0f, mus_lp;
static int mus_bc;
static u32 mus_rs = 0x2468ACE1u;
static float sintab[1024];
static inline float msin(float ph) { return sintab[((int)(ph * 1024.0f)) & 1023]; }
static inline void madv(int k, float f) { mus_ph[k] += f * (1.0f / SRATE); if (mus_ph[k] >= 1.0f) mus_ph[k] -= 1.0f; }
static void music_synth(float *L, float *R) {
    static const float NOTE[4] = {220.0f, 207.65f, 220.0f, 233.08f}; /* A - G# - A - Bb */
    mus_vol += (mus_tgt - mus_vol) * (1.0f / (SRATE * 2.5f));
    mus_int += (mus_it - mus_int) * (1.0f / (SRATE * 3.0f));
    if (mus_vol < 0.002f && mus_tgt <= 0.0f) { *L = *R = 0; return; }
    float I = mus_int, lfo = 0.5f + 0.5f * msin(mus_ph[8]), lfo2 = 0.5f + 0.5f * msin(mus_ph[9]);
    madv(8, 0.09f); madv(9, 0.047f);
    /* drone */
    madv(0, 55.0f); madv(1, 55.9f); madv(2, 58.27f); madv(3, 77.78f);
    float d = (msin(mus_ph[0]) + msin(mus_ph[1])) * 0.45f + msin(mus_ph[0] * 2.0f) * 0.22f + msin(mus_ph[0] * 3.0f) * 0.12f;
    d += msin(mus_ph[2]) * 0.40f * (0.2f + 0.8f * I) * lfo;
    d += msin(mus_ph[3]) * 0.30f * I * lfo2;
    d *= 0.55f + 0.45f * lfo2;
    /* kalp atisi: 46 -> 106 bpm */
    float bpm = 46.0f + 60.0f * I;
    mus_beat += bpm / 60.0f * (1.0f / SRATE);
    if (mus_beat >= 1.0f) {
        mus_beat -= 1.0f; mus_bc++;
        if ((mus_bc & 3) == 0 && I > 0.25f) mus_nt = 0.0f; /* her 4 atista bir motif notasi */
    }
    float p = mus_beat, e = 0;
    if (p < 0.12f) { float q = 1.0f - p / 0.12f; e = q * q; }
    else if (p > 0.20f && p < 0.32f) { float q = 1.0f - (p - 0.20f) / 0.12f; e = 0.7f * q * q; }
    madv(7, 38.0f + 42.0f * e);
    float h = (msin(mus_ph[7]) + 0.5f * msin(mus_ph[7] * 2.0f) + 0.3f * msin(mus_ph[7] * 3.0f)) * e * (0.35f + 0.65f * I) * 1.3f; /* PSP hoparloru icin ust harmonikler */
    /* tiz, ince inilti (Eb - E kucuk ikili) */
    madv(4, 1244.5f + 6.0f * msin(mus_ph[8] * 3.0f)); madv(5, 1318.5f);
    float hi = (0.04f + 0.13f * I) * lfo2 * lfo2;
    float hl = msin(mus_ph[4]) * hi, hr = msin(mus_ph[5]) * hi;
    /* nefes gibi gurultu: gerilim yukselince */
    mus_rs ^= mus_rs << 13; mus_rs ^= mus_rs >> 17; mus_rs ^= mus_rs << 5;
    float nz = (float)(mus_rs & 0xFFFF) / 32768.0f - 1.0f;
    mus_lp += (nz - mus_lp) * 0.035f;
    float br = mus_lp * 4.0f * I * I * (0.4f + 0.6f * lfo);
    /* motif */
    float m = 0;
    mus_nt += 1.0f / SRATE;
    if (mus_nt < 3.2f) {
        float q = 1.0f - mus_nt / 3.2f, f = NOTE[(mus_bc >> 2) & 3];
        madv(6, f);
        m = (msin(mus_ph[6]) + 0.35f * msin(mus_ph[6] * 2.0f)) * q * q * 0.30f * clampf((I - 0.2f) * 2.0f, 0.0f, 1.0f);
    }
    float x = d * 0.55f + h + br * 0.5f + m;
    float l = x + hl, r = x + hr;
    l = l / (1.0f + fabsf(l)); r = r / (1.0f + fabsf(r)); /* yumusak sinirlama */
    *L = l * mus_vol; *R = r * mus_vol;
}
static void mix_audio(short *out, int n) {
    static int acc[ASAMP * 2];
    memset(acc, 0, n * 2 * sizeof(int));
    for (int k = 0; k < NVOICE; k++) {
        Voice *v = &voices[k];
        if (!v->on) continue;
        u32 pos = v->pos;
        for (int i = 0; i < n; i++) {
            if (pos >= v->end) { v->on = 0; break; }
            int s = v->d[pos >> 16];
            acc[i * 2] += (s * v->vl) >> 8;
            acc[i * 2 + 1] += (s * v->vr) >> 8;
            pos += v->step;
        }
        v->pos = pos;
    }
    if (mus_vol > 0.002f || mus_tgt > 0.0f) { /* muzik: ana ses seviyesine bagli */
        float g = 8000.0f * sndVol / 5.0f;
        for (int i = 0; i < n; i++) {
            float l, r; music_synth(&l, &r);
            acc[i * 2] += (int)(l * g); acc[i * 2 + 1] += (int)(r * g);
        }
    }
    for (int i = 0; i < n * 2; i++) out[i] = acc[i] > 32767 ? 32767 : (acc[i] < -32768 ? -32768 : acc[i]);
}
static int audio_thread(SceSize args, void *argp) {
    int b = 0;
    while (1) {
        mix_audio(abuf[b], ASAMP);
        sceAudioOutputPannedBlocking(audioCh, PSP_AUDIO_VOLUME_MAX, PSP_AUDIO_VOLUME_MAX, abuf[b]);
        b ^= 1;
    }
    return 0;
}

static u32 nseed = 0x1234567;
static float snoise(void) { nseed ^= nseed << 13; nseed ^= nseed >> 17; nseed ^= nseed << 5; return (nseed & 0xFFFF) / 32768.0f - 1.0f; }
static float saw(float ph) { return 2.0f * (ph - floorf(ph)) - 1.0f; }
static float burst(float t, float at, float k) { return t < at ? 0.0f : expf(-(t - at) * k); }

/* SHEERHA yuruyus sesi: kullanicinin verdigi kayit (22050 Hz, mono, 0.77 sn) */
#define TANK_N 16979
static const short tank_ref[TANK_N] = {
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,0,
0,0,0,0,0,0,2,0,0,0,0,3,0,0,0,0,
0,0,0,3,3,3,0,3,0,0,0,-4,0,0,-4,-4,
-4,-4,0,-4,-8,-4,-4,-8,-8,-8,-8,-4,-8,-8,-8,-12,
-12,-15,-19,-23,-23,-31,-27,-31,-31,-27,-39,-35,-42,-58,-58,-66,
-73,-66,-62,-58,-58,-58,-69,-77,-96,-123,-131,-139,-127,-120,-120,-116,
-131,-150,-181,-228,-243,-255,-235,-228,-224,-204,-204,-212,-258,-285,-312,-386,
-397,-401,-363,-312,-324,-324,-351,-428,-521,-694,-779,-791,-737,-679,-648,-602,
-602,-652,-841,-1045,-1200,-1362,-1335,-1416,-1358,-1138,-1150,-1153,-1381,-1674,-2025,-2673,
-2862,-3024,-2773,-2392,-2449,-2488,-2800,-3229,-3892,-4664,-4957,-4617,-3595,-2881,-2191,-1936,
-2048,-1909,-2476,-2847,-2908,-2388,-930,123,1142,1254,910,590,-579,-887,96,1123,
2542,4255,4602,4648,4309,3533,3232,2874,3510,4151,4259,4953,5632,5146,4907,4934,
5555,6936,8012,10253,11591,11669,11453,9933,8004,7819,8833,9535,11915,13898,15163,15079,
13578,12606,11638,12321,12587,12888,15025,16027,16976,16197,13107,11156,9489,9381,9778,10546,
12186,13366,13505,10839,7665,5358,3198,3692,5327,7375,8787,9408,8976,6025,4602,4050,
3117,4637,6137,8313,10261,10990,10319,8637,6527,4139,5030,7271,8860,10774,12162,12112,
10558,8228,7252,5285,8359,7865,6897,11510,9169,8147,9092,8174,6569,3186,2538,5597,
7614,7734,8722,9655,8043,4513,2056,3391,4266,5574,5663,7051,6939,4783,3368,2118,
687,1628,3217,4621,4521,4077,3800,3128,2006,158,-494,-339,301,1250,2353,3537,
3248,1447,81,-2584,-3082,-2118,46,1971,3514,4598,3148,1659,-197,-798,69,1014,
1724,3734,4093,2561,1443,633,-571,-1512,-1666,-1412,-69,2056,2133,1963,2419,1659,
-282,-1435,-933,-555,-266,-158,-212,-1933,-2152,-4833,-7387,-8355,-6068,-4378,-3510,-3290,
-3491,-4494,-6905,-9096,-9601,-8814,-7105,-5165,-4143,-4413,-4868,-5481,-6461,-7514,-7923,-7233,
-5285,-4791,-4598,-4278,-4760,-5836,-9331,-10554,-10843,-10932,-9443,-7402,-5798,-4972,-5782,-7225,
-9208,-10322,-10376,-9208,-7707,-6276,-5188,-5435,-7144,-8540,-9319,-8988,-8301,-7410,-6303,-5844,
-6272,-7483,-7865,-8255,-8857,-8324,-7206,-5420,-4070,-3935,-2384,-1763,-2168,-2276,-3549,-3510,
-2704,-679,1497,2106,1821,1385,575,-687,-2029,-1855,656,2152,4702,4810,4293,3009,
505,-663,-1929,-856,278,2029,3422,2700,1778,1339,721,424,-96,-201,1041,771,
1747,2299,1582,1261,876,764,837,783,1450,2928,2523,1555,1014,-544,-1477,-1177,
-432,-768,444,598,972,582,-575,-1169,-1994,-1636,-1389,-112,741,810,355,193,
162,-1026,-509,-999,-1292,-640,-316,-85,-501,-174,-741,-1427,-2723,-2048,-1713,-1921,
-1898,-1778,-2017,-2797,-3148,-2511,-2739,-2662,-2982,-2334,-1971,-2376,-3028,-3244,-3769,-3911,
-4178,-4089,-3043,-2368,-2172,-2534,-3680,-3950,-4266,-4745,-4945,-4467,-3769,-2866,-1844,-1936,
-2118,-2615,-3395,-4208,-4004,-3788,-3356,-2368,-1647,-1898,-1782,-2141,-2638,-1929,-1940,-856,
-193,66,-228,-424,204,66,1111,621,1250,1512,2303,-663,1153,4559,3607,6388,
-2060,4282,4212,4586,3533,3395,7429,4953,6226,5886,6430,8266,7055,7572,8035,6677,
7626,8101,8174,6639,5435,6052,6014,8008,6662,7730,8679,6743,8070,7472,9130,8637,
8606,7954,4980,4991,6839,7221,8174,8274,7861,6801,7341,8054,7765,6693,6118,5821,
5161,6268,4629,4475,4035,5084,5211,5335,4795,4120,4390,4463,4401,4606,3491,2068,
1933,2241,1794,1153,2149,2885,2110,1288,571,-301,-521,-802,-501,-1026,-768,-1288,
-1678,-1774,-1331,-1173,-1740,-1265,-1123,-2573,-2557,-2858,-2214,-3013,-3784,-3202,-3225,-3479,
-3495,-3441,-3221,-3541,-3695,-2349,-1277,-721,-694,536,351,428,1068,872,347,4,
-258,-1315,-1651,-1331,166,910,536,744,891,710,-123,-332,-382,-1265,-1882,-1859,
-3205,-3803,-3136,-2584,-1234,-467,139,717,1103,841,390,216,-112,-1493,-2712,-2847,
-2372,-2334,-2183,-1890,-1670,-1593,-54,1366,779,1697,1616,1400,228,-1925,-3329,-4502,
-3333,-1747,-1231,-474,1431,1782,1312,274,-1292,-2403,-3020,-3082,-4289,-3954,-3626,-3344,
-2581,-2014,-1724,-2318,-3070,-3097,-2114,-1925,-2029,-1258,-879,-1030,-1913,-2191,-1605,-644,
-359,-116,224,15,-1146,-1335,-1227,-1639,-1570,-1346,-108,-228,93,181,-756,-1049,
-1736,-1863,-1678,-729,656,2712,3780,4733,4563,3151,2318,1485,532,266,374,1095,
2419,3171,3622,2434,1744,2176,1778,2365,2469,1801,1373,328,324,81,-1038,-35,
1470,2858,3757,4039,3499,2276,1732,189,-1431,-2029,-2129,-2415,-1427,-582,-243,-775,
-1713,-2245,-3884,-4008,-3232,-2496,-2149,-1103,-1744,-2041,-2662,-4077,-3622,-2619,-2870,-2604,
-1948,-1836,-2322,-3850,-4818,-5153,-4976,-4039,-3900,-3927,-3510,-3375,-3375,-4201,-5983,-7217,
-7429,-6947,-5489,-4293,-2881,-2989,-3379,-3796,-4498,-5520,-6122,-5859,-5188,-4212,-3503,-3406,
-3074,-2380,-1990,-1242,-1254,-1007,-783,-93,154,-795,-1852,-2446,-2064,-1882,-945,366,
1570,2476,2642,2214,266,-386,-1346,-1443,-135,177,1393,2808,2743,3063,1844,-93,
-802,-1512,-957,-590,-444,490,675,181,58,-1385,-2519,-2033,-1933,-1219,-451,-58,
-231,-471,-108,-255,-355,347,617,930,1624,1801,1427,-154,-1234,-2002,-2307,-1612,
-725,1053,2808,3341,2554,1774,1173,-197,-1030,-633,428,1597,2523,3229,2743,1589,
1300,806,301,1088,1207,1774,2264,2287,1331,382,-872,-1447,-1173,42,1146,2098,
2658,2353,1805,710,-154,-285,-316,42,1389,2091,1863,1481,1250,1481,563,289,
1115,1431,1582,2542,2523,1678,1088,964,305,594,1080,1531,2565,3749,4039,2816,
895,-440,-1261,-1134,-1373,-1161,-810,-66,401,-420,-2125,-3437,-4945,-4556,-3070,-2797,
-1979,-1423,-1315,-1859,-2735,-4170,-4077,-3491,-1917,150,733,1902,2075,2075,1890,1358,
1134,1142,1813,3028,3306,3283,2866,2388,2422,2357,2484,2816,2901,3614,4050,3846,
2199,872,131,19,274,987,2330,3911,4667,4633,3900,2885,1547,1038,1890,2662,
2924,3896,4883,5138,4559,3884,3244,2642,3090,3996,5107,5586,5728,5169,4494,3780,
2029,2071,2781,4089,5651,6650,7256,6693,6091,5829,5265,5103,5092,5655,5967,6029,
6322,6037,5597,5138,5111,4868,4775,5339,5767,6164,5694,4590,3703,3445,3803,4008,
4185,5273,5925,7005,6858,5636,4814,4000,3009,3267,3915,4058,4351,4451,4949,5258,
4332,3877,3090,3591,5003,5578,5265,5026,3684,2287,1242,409,567,1231,2719,2858,
3402,2812,2249,1477,328,-463,-1126,-957,-509,-39,-436,-208,-798,-1504,-1531,-1358,
-833,-355,579,1146,1030,-694,-2820,-3645,-3761,-3395,-3267,-2091,-401,598,779,694,
-104,-2102,-3553,-4170,-4023,-3398,-3163,-3483,-4127,-5929,-7757,-9138,-9188,-8085,-7067,-5493,
-5713,-6326,-7344,-8486,-10697,-13111,-13674,-13416,-11237,-8587,-6916,-6681,-7302,-8324,-9439,-10685,
-11534,-11900,-10261,-8837,-7587,-7449,-8668,-10924,-13289,-14708,-15572,-15271,-14292,-12363,-10963,-9890,
-10789,-12807,-14654,-16398,-17451,-17582,-16081,-14566,-13269,-14431,-16255,-18184,-19572,-19800,-18647,-16259,
-13104,-10126,-7827,-6307,-6885,-7977,-9466,-10608,-10542,-9208,-6797,-4991,-3815,-4428,-4405,-5867,
-6828,-6924,-5840,-3992,-1763,0,-513,-856,-2110,-3217,-3919,-4478,-3653,-1246,1701,3425,
2893,2060,883,89,-305,100,837,2160,5254,6484,6453,4667,3549,3356,3780,4266,
4737,5813,7360,7549,6399,4899,3464,1936,957,1867,3360,5184,6747,7136,6870,4864,
1852,-455,-1134,-941,351,1956,3707,4367,4251,4097,3070,1840,775,297,887,2716,
3479,2874,1655,903,193,-332,-405,455,2260,3788,3796,2993,1809,1207,27,-737,
-852,166,1184,2156,1767,879,-220,-1045,-1686,-1551,-1859,-1659,-31,825,351,-903,
-2341,-3178,-3881,-3294,-1990,-590,737,1597,1570,949,162,-941,-1909,-2584,-2808,-2199,
-1003,-1088,-1886,-2033,-2395,-2746,-2608,-2731,-1917,-143,455,320,-879,-2195,-3229,-4012,
-4575,-4799,-4081,-2824,-1805,-1902,-2770,-3842,-4490,-5605,-5956,-6214,-5879,-4779,-4428,-4324,
-4459,-4737,-5146,-6037,-6666,-6627,-5566,-3730,-3344,-3726,-4363,-4208,-4502,-4359,-4818,-4444,
-2615,-1547,-1254,-1508,-1393,-1447,-2307,-3418,-4112,-3692,-3124,-1751,-1292,-690,-764,-1439,
-2473,-3719,-3935,-2959,-1427,-436,-58,552,444,918,509,393,-189,494,1809,2442,
3124,2935,2689,2372,1381,552,891,2095,3456,4648,4513,3379,2951,1855,1339,1431,
1990,3159,5211,6315,7537,7229,6083,4799,3576,4154,5069,6546,7487,7823,8000,7410,
5686,4093,2793,3063,4976,6168,7344,7020,6357,5003,3522,2465,1929,2168,3757,5342,
6677,7723,7495,6477,5200,4386,3761,4683,6654,8656,9404,9381,8972,7946,6465,5551,
5304,6372,8482,9709,10122,9859,8247,5886,3950,2503,1956,2530,3842,4953,4826,4316,
3344,1736,505,-212,143,1285,3182,4162,4799,4991,4475,3665,2893,2507,3375,4741,
5670,5902,5763,4799,3476,1967,910,683,1049,2430,4131,5038,3692,1666,58,-1929,
-2218,-2438,-1427,-336,1169,1809,1273,-46,-2098,-2129,-2287,-2870,-1801,-505,251,717,
1242,158,-1863,-2932,-3232,-2122,-374,2133,3452,3626,2453,1728,197,-1512,-1450,-1092,
633,2257,3406,2681,2087,548,-899,-1828,-2172,-1358,278,2129,2500,2388,1261,810,
-891,-1396,-937,77,1740,3067,3190,2048,1011,1084,721,-1065,-1068,-359,1331,2542,
3009,1925,710,-474,-2052,-2368,-1508,-162,1740,2654,2260,1014,42,-343,-474,-39,
1111,3433,4301,4648,4540,3699,2851,1555,987,131,1285,3877,5366,6110,5748,4602,
3286,1786,1358,1358,1805,3560,4853,5038,4374,3441,2010,872,343,791,1821,3097,
4127,3854,2916,1774,532,-417,-741,39,1798,2866,2962,2457,1327,343,-1088,-2037,
-2461,-1701,-305,667,891,-31,-768,-1377,-1852,-2496,-2091,-995,490,1790,1412,463,
-852,-2384,-3942,-4594,-4486,-2851,-868,-478,-1076,-1809,-2731,-4089,-5227,-5015,-5045,-4181,
-3113,-3078,-3506,-4421,-4930,-5539,-6091,-5933,-4880,-2773,-1238,-1493,-1875,-3005,-3599,-3927,
-4154,-3352,-2199,-536,660,953,-50,-1084,-1952,-2754,-2982,-2800,-2110,-710,-424,-274,
-644,-1281,-1744,-2129,-1423,-170,860,1697,1080,644,332,-216,-147,312,1092,1952,
3113,3495,3387,3267,2685,1697,822,39,474,478,1014,1501,629,644,-235,-528,
-513,-170,1558,2048,1628,1817,463,-216,-714,-887,-725,162,1674,2997,3665,3368,
2835,1832,933,868,312,1003,1809,1898,1759,1342,683,818,806,575,528,390,
756,1207,1130,879,-405,-1909,-2638,-3479,-3437,-2395,-1863,-922,-177,-293,-617,-1516,
-2083,-1643,-1558,-1007,-945,-1030,-1381,-1570,-1728,-2600,-3101,-2943,-3016,-2465,-1859,-2071,
-2056,-2642,-3668,-4725,-5906,-5937,-5288,-4471,-3965,-3020,-2804,-2808,-3186,-3449,-3823,-3337,
-2222,-1369,-494,-405,-417,-883,-795,-1049,-1242,-1057,-633,351,1142,1153,841,58,
-382,-910,-1813,-2708,-2827,-2287,-1732,-1416,-2426,-3545,-4016,-4340,-4957,-4174,-3749,-3348,
-3178,-3857,-4625,-5825,-6469,-6704,-6399,-5539,-4031,-2295,-1516,-2083,-2635,-3599,-4610,-4926,
-4710,-4108,-3263,-2257,-876,-999,-779,-1018,-1339,-1408,-1589,-852,-120,852,1435,1177,
671,-166,-825,-748,582,1774,2507,3645,3159,2106,1215,656,463,1173,2561,4081,
4648,4305,3823,2982,1844,1431,1092,1007,2164,3005,3441,4039,3915,3803,3202,2650,
2426,2222,3533,4594,5663,7063,7325,7287,6982,6716,6496,6797,7503,8548,9524,9373,
9825,9485,9512,9856,10029,10199,10635,11013,11190,10994,10388,8953,8710,7688,7680,8147,
8679,9663,9412,9281,8587,8112,6851,6222,6010,5987,6295,6596,6473,5886,5207,4193,
3614,3217,3618,3742,4197,4725,4324,4174,3344,2249,2133,1759,2237,2527,2870,2970,
3063,2758,2033,1786,795,201,737,872,1308,1585,872,135,-864,-1585,-2071,-2137,
-1099,-108,93,393,-189,-690,-1720,-2029,-3190,-3634,-2569,-1798,-1504,-1852,-2777,-3537,
-3603,-4309,-4667,-4837,-3996,-3310,-3391,-4185,-5782,-6511,-6839,-7599,-7676,-6955,-6021,-5354,
-5859,-6068,-6920,-7715,-8533,-8725,-8548,-7364,-6334,-5709,-4733,-5123,-6014,-6361,-6295,-5836,
-5207,-5069,-4556,-3838,-3965,-3927,-4135,-4305,-5165,-4880,-4471,-4289,-3811,-4031,-4019,-4868,
-5836,-6696,-7325,-6573,-5786,-4934,-4440,-5018,-5547,-6230,-6534,-7067,-7348,-6920,-6330,-5555,
-4945,-5192,-6060,-6438,-6858,-7560,-8116,-7584,-6774,-5848,-5528,-5613,-6014,-6878,-7256,-7950,
-7815,-6963,-6369,-5555,-5396,-5454,-5439,-5852,-6457,-6612,-6662,-6079,-5520,-4671,-3873,-3788,
-4262,-4070,-3989,-3827,-2908,-1994,-814,-339,127,-77,-532,-833,-949,-424,-50,864,
1404,1470,1431,953,378,8,-706,-467,42,864,1782,1771,1628,1435,598,-266,
-656,-355,177,1470,1736,1933,1767,1261,795,559,305,150,339,957,2106,1890,
2214,1809,1354,1065,1285,1790,2627,3503,3757,3915,3726,3522,2777,3016,2573,3221,
3846,4328,4567,3896,3425,2461,1674,1242,1659,2330,3746,3838,4116,4147,3977,3456,
2349,1477,1196,2048,2515,3101,3013,2681,2183,1470,1312,984,937,1574,1528,1150,
540,-282,-883,-1223,-1146,-1308,-571,359,636,1339,872,12,-309,-1107,-1396,-1300,
-710,-127,829,1342,1504,467,-247,23,617,1416,2469,3302,4147,4895,4235,3807,
2874,2187,2010,2361,3078,3097,3267,3063,2642,2152,1593,1211,1142,1666,2905,3514,
3472,2905,2214,1531,1373,1292,1855,3074,4081,4806,5188,4864,4031,2893,2280,1593,
1308,2102,2426,2874,2800,2689,2773,2168,1778,1921,2172,2484,2862,2611,1524,123,
-791,-1470,-1612,-1601,-1026,-239,239,1057,710,81,-698,-1192,-1979,-2021,-1196,-613,
374,413,266,-505,-1520,-2214,-2245,-2407,-1771,-1327,-895,-636,-1427,-1632,-2743,-3186,
-2897,-2727,-1848,-1659,-1744,-1663,-1902,-2183,-2349,-2550,-1601,-652,432,1138,698,181,
-428,-1416,-1535,-1327,-841,440,1855,3024,2893,2827,1809,891,258,39,332,579,
1173,1612,1420,825,471,-629,-1285,-1481,-1960,-1886,-1786,-1813,-1582,-1855,-2530,-2878,
-3232,-3314,-2878,-2523,-2187,-2168,-2866,-3553,-4760,-4853,-4926,-4563,-3541,-2939,-2357,-2133,
-1859,-2006,-2989,-3792,-4324,-5015,-4336,-3383,-2935,-2735,-2276,-2577,-2708,-3124,-3476,-3900,
-3406,-2912,-2820,-2723,-2854,-3113,-2885,-2484,-2673,-2673,-2507,-2122,-1578,-1620,-1771,-2449,
-2469,-2361,-2010,-1288,-54,521,991,282,-312,-717,-1423,-1385,-922,-609,-444,-247,
-170,-19,282,-243,-521,-417,185,1157,2110,2746,2935,2249,1126,536,220,-69,
644,1836,2746,2577,2469,1913,1686,1261,687,609,798,1755,2299,2631,2627,2122,
1555,1447,1508,1736,2314,2835,3279,3730,3834,3398,3051,2488,2071,2338,2600,2758,
3325,3784,3591,3545,2484,1944,1720,1890,2037,1855,2496,1609,532,-320,-633,-540,
-312,266,521,1223,1288,1007,652,-69,-1207,-1269,-775,162,1072,964,1304,941,
174,-444,-1142,-1516,-1447,-1254,-922,-914,-625,-1647,-1944,-2264,-2272,-1771,-1157,-490,
-343,-579,-960,-1508,-2218,-2530,-2588,-1751,-721,262,926,1327,987,1238,933,108,
-201,-324,-158,444,444,359,-204,-525,-498,-339,-8,1161,1863,2122,2438,1863,
1204,729,390,366,849,1859,2808,3738,4552,4664,4251,3661,3753,3904,4413,4702,
5547,5829,5674,5778,5165,4756,4343,4347,4556,5686,6615,6696,6693,6357,5821,5443,
5015,5377,5543,6048,7121,7098,6932,6538,6407,6519,6477,6083,5809,5832,5975,6762,
7723,8228,7680,6862,6970,7449,8077,9219,9879,8479,6912,5616,4463,3699,2928,3622,
5080,5667,6207,6129,4914,3954,2692,1755,1234,1142,2272,4031,4841,3884,2920,1177,
980,1474,2438,3182,3036,2638,1840,1111,413,378,-351,-501,305,1319,2415,3452,
3225,2870,1130,-451,-251,-393,355,1431,2233,1890,1053,-112,-1022,-1952,-2496,-343,
926,1790,2384,2588,1979,602,-644,-1281,-2357,-1566,166,1431,1393,694,231,-1076,
-1420,-1651,-1385,-1038,-193,224,447,-158,-1485,-2766,-3977,-4135,-3877,-1798,-1034,-652,
-1157,-2677,-4783,-6496,-7684,-7398,-6318,-4610,-3368,-3433,-3630,-5069,-6997,-9069,-9948,-10114,
-8417,-6882,-4968,-3923,-4710,-5377,-6581,-7742,-8733,-8471,-7325,-6145,-5616,-5721,-6183,-7090,
-7892,-7653,-7217,-6669,-5088,-3503,-2557,-3387,-5597,-7341,-9277,-10284,-9312,-7591,-5277,-3283,
-2426,-2646,-3904,-6264,-8158,-9088,-8911,-7753,-6492,-5088,-3989,-4262,-4837,-5404,-5728,-5798,
-5042,-3684,-2407,-1072,-1531,-1747,-2993,-4320,-5366,-5227,-3738,-1794,162,1173,1107,-849,
-2615,-4239,-5092,-5169,-3221,-347,2048,3032,2550,910,-899,-2241,-2469,-1747,-1034,953,
3055,4054,3429,1771,1014,42,-301,706,2145,3630,5219,5570,4760,2820,852,-729,
-444,1273,3792,6696,7684,7283,5929,4517,2993,2314,1987,3067,4957,7279,8158,7977,
6704,4779,3410,2473,3086,4918,6986,8494,9258,8263,6542,4440,3194,2916,3657,5466,
7912,9373,8860,7533,5740,3830,2052,2195,3198,4671,7009,8143,7726,5856,3896,2083,
656,428,1894,4228,5964,6739,6307,4189,1879,374,-525,937,2314,4448,6168,6126,
5443,3306,1458,-150,-879,50,1404,3043,3649,3194,2176,135,-1558,-2947,-3368,-1624,
-150,1655,2534,1115,-509,-3383,-5559,-6106,-6187,-4760,-2503,-829,46,-451,-2064,-4370,
-6245,-6774,-6419,-4667,-3468,-1400,-606,-1763,-2932,-4621,-5539,-5018,-4266,-2272,-239,440,
841,147,-1547,-3742,-4791,-4644,-3151,-945,852,2357,1443,-85,-1771,-3248,-4351,-4016,
-2245,-282,1292,1612,833,-710,-2500,-3279,-3460,-2881,-1335,0,1412,1720,1520,23,
-2295,-3607,-3738,-2465,-837,1099,1666,1250,351,-1065,-2758,-4320,-5069,-4189,-1547,208,
1701,1358,-501,-2299,-4336,-4883,-4640,-3549,-1902,-405,208,-559,-1848,-4328,-5470,-5867,
-4856,-3730,-2326,-1485,-1373,-1705,-3622,-5856,-6855,-6847,-5261,-3310,-1589,-324,46,-633,
-2646,-4980,-6264,-6126,-4702,-2916,-1288,-540,-771,-1497,-2935,-4675,-5809,-5045,-3487,-2079,
-528,123,-278,-1150,-3036,-3738,-4880,-4637,-2862,-1192,235,845,-42,-2002,-3441,-4077,
-4158,-3499,-1639,606,1639,1335,798,-517,-2727,-3618,-3456,-1767,-116,1724,3209,3140,
1477,-328,-1551,-1774,-1535,-355,1138,2797,3892,3730,2754,883,-285,-235,405,1929,
2947,4640,5489,5207,3958,1558,42,224,1825,4228,5246,6041,6156,5026,3607,2206,
891,995,2654,5169,6758,6936,5655,4397,2245,1138,1555,2268,3344,4262,4860,4154,
2600,1041,305,-447,-498,725,1906,3337,4135,3761,2287,629,-1315,-1759,-1717,-957,
729,1211,1859,1165,-382,-2631,-3298,-3595,-2646,-1184,876,2226,2249,1366,-629,-1751,
-3884,-4012,-2511,-1663,386,1273,1848,1250,-629,-1979,-2284,-3040,-2503,-1285,440,1246,
949,-208,-1682,-3036,-3622,-2303,-964,598,1983,2249,1771,162,-1879,-2426,-2118,-1142,
590,2338,3742,2978,1339,-170,-1196,-2199,-2253,-1531,-139,945,1933,2156,1034,-833,
-2029,-2338,-2758,-2465,-1161,895,2152,1798,609,-783,-2557,-3232,-2858,-1385,-428,590,
1107,683,-1003,-2399,-3298,-3422,-2874,-2149,-995,-490,-783,-1520,-2264,-3028,-4235,-3746,
-2677,-1400,-363,336,463,-220,-1466,-2835,-3202,-2392,-1150,212,2260,2569,2326,1663,
744,-528,-563,-440,181,2430,3591,4451,4027,2854,1890,1782,1524,1308,2087,3213,
4949,5809,5080,4293,3086,2102,2449,3286,3800,4401,5489,5879,5721,4224,2677,2592,
2334,3460,4579,5890,6831,7051,6303,4513,2372,1153,2237,3962,4625,5501,6241,6484,
5038,4286,3252,2476,2986,2897,4351,5142,4733,4594,4301,3140,2299,1636,1817,3167,
4556,4347,4440,3259,2330,852,386,174,-559,1690,1867,2395,2206,-216,336,-390,
-2353,-1774,-1180,-922,420,204,926,2631,62,-1161,-1250,-2345,-1601,-706,96,2438,
2746,31,-3209,-5188,-4768,-2692,-1169,-482,-274,-1192,-706,-995,-1825,-3568,-5327,-5952,
-4559,-2989,-2272,-1034,-1670,-3190,-4070,-4216,-3468,-1099,687,872,-135,-2812,-3460,-3310,
-3425,-3090,-2584,-679,883,1215,721,-428,-1531,-1732,-2218,-2241,-1616,-1431,-1339,-1219,
-1288,-1431,-2341,-3175,-2835,-2075,-910,293,1041,1381,829,-675,-1863,-2060,-1238,-135,
386,1173,1489,1393,409,-883,-1682,-3175,-2646,-1647,270,1339,490,640,798,-1180,
-1126,-513,66,822,1782,3121,2881,710,-814,-1828,-2619,-2793,-2407,-166,2291,3807,
3942,3113,1466,-922,-1844,-2033,-702,1277,1917,3433,4004,2739,895,-922,-1169,-1119,
-316,1234,2415,3221,3950,3638,1844,42,-602,-27,1582,2534,2939,3908,4197,3271,
2199,1130,1292,1875,3124,3938,3927,2762,1285,-555,-2145,-3117,-3360,-3283,-2561,-926,
-139,598,312,-451,-1477,-2669,-2361,-1697,-201,760,598,274,-1335,-2854,-3341,-3329,
-3140,-1786,-1142,-251,320,-112,-301,-987,-1385,-1690,-1462,-1061,-548,197,663,-204,
-1462,-1624,-1458,-1126,66,1616,3043,3522,3101,2064,266,-397,12,795,1558,2484,
4602,5196,3668,2484,1921,1686,1269,1238,1597,2681,3938,4490,3865,3387,2743,2210,
1840,2395,3422,3040,2974,2750,606,-1350,-2380,-2550,-1983,-567,760,1720,2766,2361,
995,-513,-1855,-2827,-2488,-1477,-879,-656,-81,-791,-1740,-2426,-2276,-1246,-563,517,
2029,3109,2704,1848,73,-1493,-1786,-1582,-193,598,2041,3422,2777,1875,679,-108,
-420,-405,-451,-162,671,953,332,-494,-1913,-2357,-2411,-1778,-752,-575,150,424,
366,-293,-1304,-2087,-1801,197,1809,3036,4019,3580,2935,1180,370,-81,228,498,
617,525,289,-301,-1177,-2133,-3580,-4120,-4629,-5192,-4424,-4316,-4066,-3923,-4540,-5157,
-5354,-4937,-5589,-5138,-4351,-4077,-3441,-3811,-4887,-5115,-4625,-4104,-3121,-1906,-1366,-1061,
-1180,-1508,-2959,-4077,-3915,-3510,-2318,-1269,-594,-208,324,147,-1173,-2284,-3595,-3518,
-3387,-2959,-2434,-2831,-2970,-3252,-2955,-2650,-1489,-359,-278,181,355,324,251,-355,
-436,-1416,-1736,-1354,-513,370,1165,1443,648,19,-721,-760,-629,54,1184,1323,
2068,2569,1875,590,-486,-1138,-895,-363,594,1381,899,891,31,-177,-640,-582,
231,231,1227,1412,1393,879,220,359,116,355,1385,2118,3286,3032,2650,1867,
378,-837,-1489,-1161,-995,305,837,536,451,-62,-636,-1385,-1142,-1022,-644,185,
432,783,212,-189,-779,-1790,-1917,-1520,-486,1092,1821,2465,2303,1072,112,-347,
-73,440,1570,2982,3557,3433,2685,1512,19,-390,120,559,1431,2264,2133,1906,
1450,1045,1111,1134,2091,2912,3356,3148,2600,1690,-143,-1157,-1906,-1720,-903,405,
2318,2935,3429,2916,2149,1157,586,660,1207,2615,2723,3016,2449,1497,1080,544,
359,316,737,2025,1925,1697,559,-150,-663,-1377,-1138,-289,1651,2538,3568,3684,
3603,2754,1663,355,378,1400,2203,4868,4652,4895,4008,3506,3140,3074,3695,3503,
3946,3734,3294,3213,2939,1948,1813,2106,3429,4972,5092,5265,5223,3958,2947,1512,
914,1007,2002,2615,2893,3244,2935,2773,1593,1022,355,420,1165,2102,2476,2542,
1794,1794,1404,478,-204,-390,-347,363,1300,1435,567,-787,-1632,-2299,-2052,-1894,
-1092,-571,-31,93,-69,-1543,-2295,-2179,-2326,-2021,-1686,-926,-525,-582,-1065,-2222,
-3572,-3981,-3672,-3406,-2885,-1736,-1585,-1381,-2021,-2955,-3472,-4027,-3406,-3175,-2214,-1963,
-1639,-1636,-2700,-3009,-3653,-4355,-4243,-3649,-2689,-2395,-2438,-2739,-3221,-3807,-4081,-3568,
-2723,-1817,-1385,-1142,-1439,-1697,-2164,-2122,-2465,-2422,-2376,-1798,-285,-498,-810,-1574,
-2777,-3641,-4606,-3861,-3564,-2584,-1902,-1408,-1593,-3584,-4228,-4066,-2905,-1948,-876,309,
328,-984,-2299,-3067,-4301,-4162,-3252,-1427,-1018,-544,798,228,-567,-2280,-3348,-3811,
-3896,-3776,-1921,-660,-278,-1188,-2696,-3113,-3094,-3055,-1693,417,1940,1967,1045,197,
-1736,-3109,-3614,-2928,-2122,-949,2037,4019,2492,775,-1315,-1994,-3059,-3178,-852,1092,
1574,1767,1855,-81,-2114,-3221,-2646,-1778,-702,702,2708,2457,1007,-243,-1335,-1400,
-1026,-351,1963,2677,2743,2735,679,-1528,-2943,-2924,-976,1200,2654,2700,1794,-351,
-2986,-4019,-3456,-1022,899,2010,2646,2654,1427,-39,-2392,-5296,-5586,-3360,424,2642,
3715,3958,2885,420,-1319,-2272,-2233,-1258,818,3429,4220,2835,1157,-621,-2966,-3911,
-2353,517,3097,5894,7804,6820,3491,-771,-3067,-4259,-3919,-1161,3051,6901,9370,9605,
6847,3738,370,-258,1072,3144,5412,7769,8587,7514,4525,957,-424,-1234,104,2665,
5651,7449,7607,5443,2345,-1246,-4293,-5042,-3661,-158,4066,6565,6592,4914,1643,-991,
-3144,-4498,-3773,-717,2372,3395,2341,606,-1809,-4633,-5524,-4941,-2731,255,3784,6141,
4679,1088,-2110,-4336,-5578,-5620,-3846,683,3433,5015,4910,1987,-671,-2588,-2835,-1840,
131,2839,5042,5470,3861,1312,-1535,-2692,-2233,378,3857,6029,7082,6477,3788,683,
-2249,-3518,-2199,301,3101,6149,6947,5566,3348,436,-1543,-2338,-1763,498,3815,5979,
5555,2935,-575,-3240,-5304,-5234,-3452,-513,2438,4775,4714,2735,-806,-3163,-4725,-4895,
-3591,-567,2260,3306,1836,-505,-3148,-5396,-5288,-3811,-1489,690,2750,3368,2341,-1115,
-4031,-5065,-5532,-4540,-1771,1111,2118,2280,1146,-1049,-4613,-7302,-7067,-5192,-2635,301,
1747,1636,-89,-3024,-5366,-7082,-6743,-4918,-1470,941,1894,386,-1555,-4116,-5964,-7290,
-6596,-3738,-1088,1531,2206,1400,-1466,-4930,-7071,-7267,-6554,-3360,-420,1940,2484,1319,
-1273,-4286,-5709,-5782,-4251,-2118,366,1477,1350,-999,-3587,-5018,-5751,-5624,-3279,-193,
2245,2901,1659,-266,-3576,-6747,-7599,-6488,-4193,-1512,906,2515,1447,-1358,-4208,-6604,
-7198,-5659,-3240,-15,2353,2924,1655,-1130,-4158,-5782,-5562,-3422,-706,1477,3780,4525,
2480,-555,-2708,-5130,-5111,-3209,-258,2430,3425,2881,1092,-1555,-4266,-5879,-5613,-3294,
-667,2276,4297,3823,748,-1801,-3020,-4293,-3746,-1944,1373,4089,5261,4293,2461,-432,
-1439,-787,899,2635,4374,6754,7522,5609,2584,-15,-991,-463,737,3121,5466,7603,
7939,5832,2943,505,-528,374,2793,5273,6970,7522,7275,5613,3217,710,-397,1485,
4305,7456,9736,10064,8783,6226,3487,1798,1304,2808,4810,7429,8872,8941,7024,4760,
2773,991,694,1369,3657,6118,7514,7395,5354,3074,775,494,235,702,2820,4748,
6527,6126,3383,474,-1045,-1817,-1038,73,1150,3132,3572,2503,-112,-2966,-4405,-4405,
-2824,-525,1439,3298,3742,2708,0,-2635,-4108,-3626,-2233,12,1551,2403,2064,417,
-1821,-4293,-5219,-5477,-4351,-1848,-309,1072,509,-1354,-2658,-4494,-5416,-6322,-5111,-2951,
-1983,-1489,-2727,-4444,-6099,-6758,-7360,-6639,-4860,-3410,-1389,-1227,-2600,-4687,-6288,-7032,
-7105,-6511,-4968,-2596,-486,-93,-1906,-4073,-5717,-7140,-6939,-6311,-5153,-3221,-1771,-1165,
-2322,-3973,-5805,-6808,-6801,-5447,-3452,-1952,-1493,-1940,-3888,-6249,-7761,-8621,-7263,-4737,
-2746,-806,644,1315,447,-1740,-2403,-1744,-251,1369,2681,3445,2457,1720,987,1616,
1643,1817,2962,3792,4698,4343,2908,1076,-744,-1990,-3078,-2557,-729,2461,5477,5736,
4162,1825,698,644,1011,1612,1925,3225,3803,2858,856,-1805,-2874,-2118,46,2669,
5620,7009,6997,6060,3881,914,-1331,-1308,729,2365,2565,3024,3283,3526,3094,2577,
1886,1832,1755,2079,4247,6145,4980,3761,2438,490,-39,-536,-154,1859,3846,3965,
4583,3545,1828,1412,1150,1177,1551,2083,2646,3518,3136,2272,1979,3086,4100,4135,
4154,4637,4691,4058,3958,3221,1902,2179,2654,2507,1983,2550,3398,4077,4637,3927,
2843,2365,2793,3337,3584,4046,4737,5416,4694,2812,1423,1088,374,-420,459,451,
-930,-729,-420,-1030,-594,-571,351,1420,2222,3190,4521,4502,2550,1026,694,-667,
-1882,-1616,-779,-714,-255,297,1844,2295,1601,-995,-2588,-2712,-1404,1369,490,-1065,
-1354,-1705,-243,-31,-1655,-2847,-2600,-941,795,829,-891,-1007,-8,972,1115,-683,
-1095,-166,100,-154,-247,-282,-1204,-1215,-166,1477,2777,2804,968,-235,-1377,-2781,
-2106,-73,2299,3695,4216,3352,2550,1099,382,-66,-451,-405,-498,-555,-833,-1111,
-417,-1466,-2939,-4027,-3861,-2095,-501,528,-1165,-1952,-2106,-1435,-1184,-1562,-2638,-3113,
-2604,-2750,-3151,-3927,-5072,-5709,-4991,-4922,-5192,-4448,-3043,-2210,-1836,-1678,-2176,-2102,
-1146,-829,-1281,-2338,-2762,-3441,-5038,-5616,-6963,-7603,-7476,-5570,-4131,-3213,-1867,-2237,
-2037,-2928,-3259,-3653,-4455,-4613,-5219,-5524,-6079,-6064,-5393,-5107,-5690,-5512,-4189,-3584,
-2754,-1771,-1940,-1265,-544,621,613,1497,1258,339,-224,-174,-359,85,-625,-1520,
-1053,166,671,-775,-1859,-3321,-3792,-4301,-5034,-3850,-2334,-1612,-1570,-1470,-879,-698,
12,-413,-559,-23,309,602,1562,1153,1053,2203,2854,3121,3553,3406,2854,2503,
1867,860,1080,995,1828,2766,1863,810,-174,-1161,-918,-1227,-960,-62,1315,1682,
2048,2338,2172,2399,2534,2569,2399,2365,2426,3229,3742,3452,2986,825,-189,166,
316,1022,1053,602,158,1103,706,-19,-937,-852,-224,-247,-62,-1246,-1068,-1373,
-1323,-2095,-2989,-2218,-1555,-1026,-1157,-525,-382,77,282,401,-617,-1119,-436,660,
451,521,193,-89,-899,-1632,-2384,-2700,-2287,-679,1057,1416,575,474,1204,1342,
1477,-93,-255,-494,-671,-868,-486,-420,-3043,-3213,1011,1115,2233,-2295,-3028,-3653,
108,-1906,-5296,-4961,-3819,-3097,-1516,-1620,-914,-312,316,2361,-498,-3186,1516,2280,
1292,-1119,-2719,-3070,231,2399,1817,428,1755,3128,3178,3479,2469,2677,5508,5018,
4054,5319,4837,6172,4120,1720,2754,6677,7576,6014,3807,760,1173,2006,3476,3931,
3483,3896,3962,4112,3757,3144,3738,3506,2650,2037,2399,2542,4035,5042,5177,5177,
5354,4980,4374,3584,3584,3711,2642,3838,3746,4081,3830,3881,4262,4814,4806,4509,
3595,2507,2365,2997,3773,3028,2993,2858,3190,2500,1192,440,517,1342,1362,725,
1107,760,424,-409,521,181,-378,96,8,-108,-868,-1697,-2145,-428,-343,-710,
-1713,-1840,-1844,-1288,-1265,-2642,-2646,-2430,-3090,-3580,-4255,-3259,-3433,-3533,-3368,-4116,
-5883,-5207,-5582,-5439,-4706,-5030,-3888,-3290,-3703,-4355,-4575,-4648,-3622,-3418,-3850,-4151,
-4012,-3614,-3935,-3136,-3487,-4502,-4984,-4008,-3560,-2716,-1867,-1686,-598,-579,-1852,-2959,
-2017,-1778,-1092,-447,-447,-424,-1231,-968,-1246,-1369,-1570,-768,-224,158,-613,-116,
613,852,1566,1207,984,1362,1771,2673,1659,926,1231,918,1454,1269,2206,1520,
1497,2384,1863,1825,1566,1956,2407,2993,2870,2631,2928,3356,4544,4856,4432,3869,
3375,3479,3661,3005,2488,3263,4131,4185,3919,2781,2615,2862,2735,3267,3530,3688,
3580,3614,3530,2461,1435,1747,1720,1477,1886,2199,2573,2102,2010,1616,872,1416,
2095,1651,1809,2060,1443,1003,1450,710,93,324,1601,2384,2476,2638,976,428,
648,108,-868,-1686,-328,509,1038,741,-131,-752,-1142,-247,181,-239,-35,-262,
-278,-714,-1759,-2353,-1967,-2091,-1605,-2191,-2608,-1732,-1906,-1639,-2210,-3329,-3503,-3105,
-3422,-4023,-4143,-3344,-2835,-2627,-2773,-3479,-4131,-4112,-4019,-3981,-3965,-3803,-3240,-3190,
-2993,-3584,-4085,-4463,-3722,-3205,-2812,-2480,-2449,-3067,-2750,-3105,-3942,-3452,-2897,-1755,
-1751,-2129,-1798,-2469,-2635,-2743,-2592,-2473,-2168,-1188,-432,-77,170,-656,-1018,-505,
-351,-363,-1014,-586,-316,532,-282,-1431,-1524,-841,-69,-251,309,193,999,1385,
1933,1057,679,671,1196,1084,1146,1605,1443,2206,2214,2299,2052,1566,1632,1921,
1936,1547,1300,1354,1485,1875,1755,1763,1825,2446,2997,3036,2257,1936,2361,2091,
1817,1528,1582,2411,2700,2731,2627,1817,1747,1998,1489,1215,976,760,972,1200,
644,89,96,-482,-1261,-1485,-1574,-1053,-1458,-1744,-1620,-2168,-2129,-2573,-2569,-2260,
-3209,-3163,-3418,-2820,-1778,-2276,-2650,-2006,-1670,-2025,-2141,-2465,-2179,-2473,-2681,-3310,
-4332,-3989,-3896,-2731,-1763,-1956,-2021,-2098,-2002,-1269,-2156,-3186,-2677,-2716,-2353,-2407,
-2623,-2446,-2075,-1601,-1111,-768,-1855,-906,-366,-725,-540,-193,-143,459,-189,0,
-235,-860,-266,-440,-933,-1913,-2017,-2584,-2056,-1763,-1377,-598,-46,1238,1165,733,
239,-401,-451,-764,-1150,-1933,-1562,-926,-648,-536,-185,-906,-494,-216,-154,328,
663,1192,2434,2951,2473,1778,1990,2519,2075,1952,1744,1639,2280,2800,2843,2665,
2731,2619,2380,1805,1061,324,220,-181,193,104,31,-633,-567,-756,-174,-397,
-366,278,1095,1346,825,579,544,1979,2430,1474,-212,-1153,-1119,-621,-42,671,
1616,1300,1038,413,-289,19,-42,864,455,-1111,-2311,-3950,-4953,-4887,-4351,-2561,
-351,617,733,-922,-3553,-6118,-7800,-7572,-6268,-5215,-2897,-1489,-1053,-501,-1960,-2557,
-2716,-1489,135,621,1207,1084,1304,544,-937,-3348,-3186,-903,2276,3946,5697,6858,
5524,3965,2075,667,-852,-1045,1763,4386,4401,4505,4451,3267,2122,2044,2712,3580,
4698,5994,5871,3877,1196,-108,-1180,-2083,-833,1393,4077,6546,7641,7476,5069,3055,
1852,625,1188,2480,3757,5435,5944,5767,4413,2962,2345,3101,3719,4343,4467,3927,
2989,1161,15,-1690,-2839,-1393,359,1250,2824,3533,3055,1551,-270,-197,-1454,-1898,
625,2905,3611,2264,1204,521,-1342,-2804,-2662,-2496,-795,-112,876,648,-1134,-1485,
-1273,-1875,-2064,-471,1254,2214,702,-633,-1890,-4324,-5528,-4961,-4154,-3202,-1165,-15,
964,451,-1454,-2658,-3892,-2476,-1215,-231,694,1632,1740,1281,-19,-933,-760,-432,
1238,1659,2565,1821,1848,251,-806,-1570,-1026,355,1277,3298,4737,3800,1690,-189,
-1531,-3105,-4224,-2403,-579,895,1944,2253,1045,-930,-1512,-1072,-1855,-1555,201,2176,
2480,1497,1589,147,-899,-27,1045,1987,2561,3375,5026,3734,1948,756,201,69,
725,1990,3707,4559,5138,5782,3884,2631,1933,1636,2272,3256,4077,4471,4529,4648,
3202,2345,2476,2793,4687,5906,6461,7044,5227,2970,2704,872,-555,216,2719,3996,
4775,4494,4409,1882,-567,-883,-1578,-1886,-1014,1315,3449,3491,2133,1107,-23,-1558,
-2048,-1616,112,2457,3240,3240,1211,-1238,-1616,-1659,-714,818,2295,4046,4760,4903,
2878,471,-1095,-1269,212,2635,2735,4058,6153,6538,3387,660,-135,-3958,-2631,-960,
4810,4775,6635,4799,-1389,-42,1728,-810,-1690,3124,3834,4085,5096,5686,1146,428,
420,-1099,224,1188,3402,2758,1331,-505,-1639,-2542,-3603,-2708,-937,505,3221,3811,
1948,-1119,-2484,-3059,-3456,-1875,-297,1238,2515,1886,-930,-3954,-6708,-6901,-6218,-5755,
-3275,-2955,-2588,-2731,-4756,-7325,-8779,-9188,-8513,-6943,-3965,-3086,-3082,-3097,-4583,-6411,
-7858,-8583,-7699,-5277,-3244,-3109,-2677,-3368,-4494,-6072,-7105,-5655,-5165,-2932,-1562,-1142,
-2137,-3198,-4563,-4976,-4417,-4289,-2962,-158,1454,1061,648,-1123,-3645,-5385,-5667,-5748,
-4359,-2453,-667,-270,-1404,-3097,-4023,-4490,-3811,-1836,-1038,127,1531,2318,1605,-89,
-1184,-1605,-895,660,1798,2951,2970,2554,1960,143,-482,-1450,-575,1701,2330,3800,
4239,3437,2237,879,409,-417,285,2253,3055,4120,3823,3317,1315,505,-255,-687,
1065,2962,4907,5088,4625,3526,1200,-170,-150,471,1643,2878,5258,5717,3881,1296,
-995,-2179,-1794,-409,775,1921,2800,2488,1223,-93,-1794,-2669,-2673,-1285,-247,147,
729,336,-879,-2237,-2419,-2095,-1057,-467,1393,2179,1103,-374,-2365,-4405,-6064,-5798,
-4143,-2006,-4,1516,1520,-208,-2712,-4008,-3599,-3533,-2997,-1728,-1389,-2561,-4208,-5933,
-6982,-6596,-5173,-2476,-347,598,540,521,-891,-2766,-4532,-4698,-3888,-3603,-1323,463,
1670,1423,960,-62,-999,-1470,-833,193,1701,3271,4112,3429,2384,1798,58,77,
714,941,1053,1709,1956,1643,1277,54,4,282,926,1443,1068,255,787,636,
787,-914,-702,1308,2947,3533,4016,4490,3375,3136,2839,2029,397,-170,972,2037,
2473,2430,2129,1736,1138,231,413,-355,-239,-19,1724,2446,2014,1285,660,-262,
-548,-1632,-1763,-1045,498,2176,2573,1601,170,224,339,-366,131,606,1146,1327,
100,-1786,-3846,-4351,-3576,-2095,-1763,-1250,-1651,-197,12,-3074,-7117,-7040,-6257,-6133,
-4880,-3360,-3595,-3827,-3719,-6199,-8039,-8498,-7499,-6970,-5952,-4228,-3483,-3788,-4652,-5879,
-7233,-7584,-6959,-5400,-5096,-3599,-3506,-4289,-5744,-7302,-8043,-6376,-5184,-3985,-2449,-2160,
-2241,-3803,-5204,-6079,-6033,-5296,-4062,-2935,-1265,-814,-1315,-2156,-4158,-4953,-4937,-3344,
-1778,-374,582,752,876,-548,-2723,-3757,-2642,-1585,-62,1674,2145,2322,1705,251,
-1138,-2523,-1616,185,2187,2442,1354,933,301,-768,-690,-775,247,1855,3861,5099,
4764,3514,2395,1404,366,247,1119,2322,2986,3545,4482,4004,2071,845,814,1616,
2141,3576,5003,5292,4590,2962,1801,1238,1169,2233,4147,5481,6122,6889,6180,4563,
3101,1913,2041,3090,4243,5281,5570,4991,4023,2743,1682,1485,1720,3198,5146,5840,
6538,6457,5493,4008,2095,1782,2654,3607,4714,4926,5045,4343,3275,2457,1076,903,
1906,4000,4829,4957,5103,4741,3514,3094,2461,2372,2646,3379,4147,4247,3580,2758,
1531,702,737,760,1593,2214,2928,3263,2581,1288,351,-224,274,1381,1867,2561,
2885,3495,3383,2530,1501,1107,625,1053,2033,2739,3024,3483,3495,2974,2122,1227,
1655,2125,2183,3271,2800,2473,2102,1690,1022,671,579,1628,2773,2866,1940,1277,
999,424,-54,-116,-386,667,1894,3256,3121,2843,2384,1728,690,-555,-903,-19,
1119,1983,1801,1211,1092,216,-636,-1940,-1717,-1578,-690,123,779,112,-1123,-1551,
-2461,-2160,-1454,-1747,-1882,-1508,-1755,-2191,-3630,-4440,-4463,-4081,-3410,-3155,-2924,-2449,
-2303,-2581,-3788,-4617,-5030,-3869,-2025,-1439,-1971,-2557,-3626,-4343,-5454,-6465,-6716,-6110,
-4860,-3314,-3244,-4517,-5609,-5883,-5717,-6720,-7190,-6160,-4575,-3352,-3368,-4648,-6060,-7152,
-7452,-6789,-6642,-5339,-4509,-3634,-3549,-4212,-4999,-5948,-6264,-5292,-4667,-4305,-3317,-3005,
-2881,-3383,-4679,-5728,-5898,-5234,-4324,-4239,-4467,-4008,-3911,-4208,-4475,-5423,-5987,-5535,
-4031,-2847,-2523,-2600,-2635,-2376,-2835,-3217,-3506,-3641,-1848,-1744,-1049,-1520,-2083,-1342,
-2824,-2847,-3113,-2770,-1435,-216,-274,-1551,-2179,-2191,-2075,-1871,-1852,-1146,-1080,525,
1431,528,-359,-1018,-1034,-856,-239,374,1636,1875,1809,1458,332,-46,-729,-147,
1030,1747,2554,3043,2874,2010,1763,887,266,733,1917,3097,3221,3113,2959,2183,
1736,629,-444,-717,309,968,1157,764,555,-162,-741,-170,-1400,-1890,-1589,-1281,
-1057,-1231,-1342,-1605,-1312,-1659,-933,-837,-374,856,872,579,-42,-1115,-918,-590,
-343,93,177,602,729,-278,-717,-1292,-1011,-845,-401,270,752,1103,1612,1285,
810,-42,-127,270,617,945,2083,2631,3186,3194,2754,1994,1161,1987,2365,3055,
3148,3657,3460,3695,3020,2804,2789,2758,3429,4124,5057,4548,3757,3298,2866,3275,
2878,2735,3591,4548,5489,5663,4432,3734,3194,2824,2253,2287,3391,4872,5377,5034,
4694,3676,3676,3946,3900,3668,3626,4594,4833,4667,3761,2839,2569,3236,4158,4282,
4212,4444,4621,4104,3398,3063,2434,2723,3792,4255,4544,4633,4775,4309,3618,3055,
3043,3634,4664,5447,6006,5084,3580,3337,2461,2330,1921,2164,3194,4100,4876,4197,
3437,2422,1902,1308,648,15,671,1304,1674,1462,108,-825,-868,351,1423,1103,
1454,1138,1983,2025,521,135,-293,814,1921,2770,2600,2989,3537,3113,2176,170,
-201,-19,1258,1655,1817,1512,1416,1840,1732,1319,1269,1358,1936,2380,2195,2064,
1072,316,212,-390,-779,-517,355,1960,2503,1512,336,-413,-903,-586,-247,-663,
-810,-35,494,127,-582,-2048,-2689,-2731,-2638,-2766,-3580,-3360,-2951,-3279,-4019,-5126,
-5555,-4968,-3838,-3776,-3483,-3028,-2411,-2102,-2380,-3904,-5003,-4833,-5177,-4374,-4243,-3738,
-4027,-3483,-3688,-4143,-4644,-4822,-3888,-3738,-3703,-4270,-4590,-4814,-4710,-4671,-4756,-4930,
-4409,-3672,-3009,-2831,-3514,-4278,-5015,-5354,-5045,-4876,-4274,-3016,-1697,-1173,-1431,-2291,
-2388,-2415,-1693,-1747,-2264,-1678,-1701,-1435,-1801,-2723,-3063,-3101,-2546,-1157,-347,-116,
447,586,-984,-3128,-4413,-4004,-1670,467,2187,2808,2947,2164,1049,-548,-2843,-3854,
-3823,-1855,336,2708,3769,4444,4220,2307,1103,220,154,737,1724,1933,2511,2631,
2492,1863,1277,648,536,1763,3074,4401,4617,3464,1072,-193,-957,-2272,-1755,-8,
756,2434,2700,2723,1107,-12,-752,-1593,-2469,-1643,-216,1366,2982,2858,2615,2905,
2881,2812,3013,3414,3676,3726,3151,1713,378,-906,-1119,-729,58,706,2141,2311,
1578,366,-1377,-2619,-3121,-2326,-1612,-617,46,528,864,663,-440,-1574,-1902,-1747,
-1192,42,478,640,278,305,374,150,420,1450,3391,4289,3915,3190,1682,413,
-856,-2172,-2422,-1597,-1138,397,721,953,528,46,-914,-1277,-1778,-1323,-525,1180,
1759,1697,1643,1373,1358,1686,1963,1909,2862,3641,3680,3437,2781,2492,2542,3175,
3780,3699,4467,4586,4710,4629,3410,3151,2569,2939,3236,3668,3568,3749,3931,2978,
1809,833,297,201,914,1099,1713,1354,2133,1917,1014,999,717,1173,1261,1666,
2249,2122,2133,1894,1643,1543,1026,1323,1647,1763,1836,1647,1204,-177,-748,-1177,
-1987,-2118,-1709,-903,-698,-1281,-1697,-2426,-2534,-2955,-3603,-3773,-4286,-3383,-2851,-2168,
-2268,-2743,-2881,-2600,-2341,-1998,-2280,-1809,-1238,-984,-1092,-1855,-1921,-2214,-1990,-1601,
-2326,-2037,-1601,-933,-887,-1389,-2152,-2584,-2727,-2677,-2843,-2446,-2469,-2812,-2789,-2820,
-3711,-4224,-4583,-4702,-4652,-3931,-3915,-3618,-2935,-2935,-3722,-4043,-4027,-3715,-2037,-1663,
-1539,-1477,-386,39,104,-409,-355,-77,39,228,27,-478,-247,343,208,-428,
-775,-1177,-579,-795,-771,-1682,-1983,-1967,-2044,-2091,-2010,-2102,-1686,-1462,-1439,-1462,
-1917,-1558,-1285,-1045,-1350,-1288,-1219,-852,-409,640,991,1196,987,1389,1146,1169,
833,498,779,1234,2199,1902,1909,1840,2125,1551,235,69,-309,401,625,949,
1092,1273,1396,1184,1420,579,729,1929,1728,1524,856,806,1150,1504,2179,2372,
2781,3877,4019,3649,2743,1771,891,980,1474,2037,2746,3780,4081,3877,3641,2970,
2480,2291,2530,2719,3279,3020,2939,2665,2415,1558,933,1632,1705,2453,3275,3009,
2696,2106,1092,625,77,-42,1254,2056,3097,3175,2635,1917,1717,1736,1350,995,
822,937,1585,918,31,-455,-1231,-1659,-1728,-1809,-1080,594,1184,991,35,-1119,
-2550,-2889,-3229,-3483,-1936,-378,-2260,-1065,-355,-1057,-2584,-3209,-2542,-1948,-775,-1041,
-1558,-1281,-1169,-2095,-2704,-3171,-2951,-1813,-1219,-837,-1524,-2561,-3090,-3969,-4548,-4841,
-4451,-3109,-1709,-706,-675,-1207,-1346,-1740,-2388,-2689,-2419,-1481,-976,-640,-667,-1315,
-1088,-1007,-1647,-1261,-1520,-887,-440,-960,-748,-1366,-1944,-1944,-2650,-2075,-1150,23,
490,478,220,-972,-2210,-2218,-2804,-2488,-1292,-351,775,1115,1146,540,-636,-1609,
-1088,-1184,-752,73,1238,2114,1555,822,112,23,185,949,1663,2160,2712,2264,
2156,1423,999,675,1049,2322,2962,3857,3830,3433,3626,3009,2376,1690,2241,3151,
3067,3530,3491,2642,2183,1690,1821,1709,1670,2681,3572,3927,3684,2646,1512,201,
-258,-58,343,1161,2685,3252,3194,2523,1759,1759,1875,1967,2176,3279,4201,4289,
4421,3105,2237,1589,1180,1651,1975,2554,2137,2480,1890,1014,328,359,343,887,
2241,2303,1859,1373,436,123,-347,-625,-258,980,1620,2422,2816,2307,2237,625,
-282,-436,-498,397,1666,2365,2172,1524,575,-158,-652,-825,-822,239,1026,1366,
1817,1312,355,-895,-1115,-868,-1258,-73,791,1115,598,-185,-933,-1724,-1620,-1516,
-336,231,293,590,-12,-1007,-2025,-2997,-2723,-2114,-1790,-933,-301,-729,-1377,-2573,
-3533,-4170,-4644,-3931,-2881,-1809,-1389,-1431,-1771,-3055,-4181,-4621,-5092,-4201,-3884,-3163,
-2492,-2557,-2669,-3503,-4212,-4841,-4930,-4131,-2785,-2110,-2480,-3067,-3487,-4625,-5207,-5215,
-4598,-3321,-2033,-1169,-775,-1285,-2469,-3043,-3549,-3537,-3113,-2253,-1501,-860,-586,-976,
-1666,-2056,-1717,-1111,-652,104,972,953,509,-19,-752,-1231,-1416,-486,505,1585,
2827,3140,2935,2399,1751,1269,798,1535,1844,2851,3460,3873,4043,3776,3032,2176,
1909,2311,3159,3842,4143,4108,4070,3155,1670,1030,1084,1717,2723,3707,4201,4228,
4220,4286,3965,3838,4050,4899,5115,5921,5578,4351,3977,3205,2665,3094,3877,5042,
5643,6770,7337,6650,5640,4324,2446,1288,617,586,933,1844,2750,2770,2395,2014,
1574,1913,1929,1751,1477,930,602,-694,-2264,-2689,-3198,-2581,-312,806,2527,3815,
4108,3449,2079,775,-413,-783,-690,-139,-135,305,629,393,417,-58,100,-50,
174,166,77,-162,-1246,-1393,-1736,-1693,-1921,-1234,-170,1308,1828,1539,1211,42,
-1022,-1396,-1840,-1531,-845,-50,243,35,77,-532,-1319,-1535,-1169,-1481,-798,-567,
-46,193,432,-73,-744,-1315,-1933,-1821,-1960,-1936,-1574,-1389,-1987,-2750,-2816,-3070,
-2592,-2353,-1574,-1061,-1458,-1377,-1690,-1890,-2071,-1385,-787,-702,-127,-212,-316,-683,
-1597,-2091,-2638,-2935,-2488,-2334,-1771,-910,-336,-120,-120,-968,-1292,-1204,-521,46,
540,606,1119,1080,1142,922,-104,35,158,648,1095,1805,1778,1246,999,509,
879,1014,1562,2087,2341,2511,1867,1068,251,397,679,370,405,903,825,852,
366,-359,-1223,-1659,-1204,-1092,-652,-123,123,312,-282,-1242,-1987,-1755,-1014,-617,
-73,-81,486,717,802,386,-579,-366,-482,-552,-1045,-1373,-1462,-1396,-1624,-1616,
-1570,-1450,-1238,-1157,-509,-532,-1535,-2438,-3194,-3182,-2588,-1886,-1219,-463,-42,463,
363,-903,-1458,-2291,-2152,-1674,-1724,-1076,-1080,-409,-162,-467,-879,-1007,-467,8,
-85,-517,-1207,-1250,-1713,-2372,-2874,-3368,-2438,-2091,-2426,-2434,-2770,-2619,-2962,-2403,
-2677,-3252,-2638,-2257,-1674,-1960,-2380,-2716,-3194,-3815,-4135,-4197,-3695,-3167,-2797,-2326,
-2611,-3641,-4278,-4486,-4274,-3950,-3607,-3641,-3337,-3059,-3051,-3275,-3437,-3487,-3028,-2538,
-2604,-2908,-2434,-1859,-1593,-1416,-1701,-1450,-606,127,687,856,1589,1466,1026,1308,
478,204,-343,328,1234,1871,2307,2789,3144,3294,2843,2334,2349,2411,3607,3896,
3973,4282,5022,5115,4548,4347,3811,3499,3433,3611,4370,4505,4266,4054,3441,3202,
3140,3410,2962,2939,2762,3437,3036,3009,3661,3587,3036,3510,3638,2866,3043,2280,
1890,1528,872,710,575,590,490,883,397,594,737,-420,-1354,-1782,-2426,-2426,
-1497,-1578,-482,-903,-1281,-1423,-1003,-2021,-2083,-2322,-1963,-1462,-1616,-1859,-2604,-2893,
-3070,-2843,-2503,-2399,-1809,-1531,-1470,-1840,-2295,-2955,-3020,-3171,-2214,-2322,-1593,-1597,
-1377,-1763,-2422,-2280,-3055,-2295,-1393,-312,0,513,598,582,301,-382,-185,-621,
559,1412,1558,1285,1304,2469,2631,2237,2010,2500,2565,1790,1960,1593,1458,1940,
2403,2646,2650,2496,2955,3148,3468,2816,2048,1543,2006,2746,2723,2426,2596,2546,
3105,3136,2712,1848,1678,2569,3325,4301,4085,4166,4683,4382,3024,3649,5188,2118,
945,3232,5825,6727,5477,3985,3726,3672,3977,4397,4725,5825,5111,3923,3425,5038,
5971,5069,4104,3310,4270,5296,5632,5898,4332,4367,5111,5485,5404,4621,4899,5535,
6118,5616,4849,3649,3290,3499,3800,4178,3356,3472,3946,4455,4386,3676,2789,2473,
2584,2388,2465,2654,2797,3688,2982,1597,640,393,806,1269,1130,289,-706,-768,
-428,-837,-2075,-2604,-2511,-2376,-2318,-2079,-2257,-2141,-2577,-3090,-4058,-4536,-4154,-3530,
-2743,-1747,-1709,-2584,-2978,-3676,-3175,-3850,-3954,-3094,-2422,-1740,-2542,-3333,-4463,-4706,
-5088,-5508,-5809,-5551,-5045,-4023,-4424,-5485,-6338,-7564,-6747,-6126,-5570,-5613,-5613,-4594,
-4845,-5169,-5011,-4961,-4644,-4644,-4895,-4486,-4417,-3780,-4259,-4806,-5277,-5292,-4910,-4656,
-4679,-4621,-4841,-4397,-4355,-4212,-4860,-5184,-4999,-5096,-4675,-4421,-4633,-4922,-4648,-4579,
-4598,-4660,-4922,-4421,-3692,-2727,-2758,-3209,-3850,-3857,-3807,-3499,-3163,-2546,-1863,-822,
-1400,-1574,-1906,-1805,-1319,-1840,-1832,-1389,-756,235,31,-633,-1076,-729,-305,-54,
208,930,1350,1875,1431,1265,1288,582,991,1447,2172,2569,2530,2488,2488,2318,
2253,1508,2064,2068,1859,2901,3090,3680,3734,3464,3746,4019,4613,4363,4289,4297,
4050,4617,4278,3811,4405,5057,4432,4124,5130,4216,4768,4559,3479,3545,3256,3151,
2557,3325,4050,4081,4054,3317,2997,2789,2465,1373,1666,1663,2303,2071,1308,1242,
513,-447,-220,532,891,1933,999,1921,1906,1555,656,-2959,-2183,-2095,-1095,1794,
-1543,-1431,193,-189,2087,1346,-1180,-1246,-1585,15,2191,3850,3283,2878,2908,2195,
818,-189,509,2287,2503,251,-2334,-4151,-5817,-5304,-2754,-968,1508,2021,1389,1312,
760,1828,2503,2519,1354,814,278,343,-660,-1088,336,883,1435,2060,590,-964,
-4833,-6307,-6403,-5651,-5308,-4270,-1231,-629,-1354,-3429,-4390,-3117,-2820,-3668,-2862,-5177,
-5346,-2044,-667,-2249,-3460,-3020,-4513,-2561,-1809,-3175,-4070,-2650,-3911,-5076,-6631,-7452,
-6153,-5007,-2789,-27,305,-2098,-3055,-2974,-3792,-4235,-5655,-7869,-6523,-2507,926,-131,
-3422,-4683,-4544,-5107,-5018,-4185,-4108,-1219,980,-39,-1431,-4131,-3776,-2739,-2646,-1643,
-748,-1088,-926,-1188,-3873,-3699,-4378,-285,2681,-1315,-120,-297,-2712,-3248,-4664,-5096,
-6774,-3881,1597,2453,1589,1744,-964,-3580,-3275,-5277,-5447,-4664,-1882,3248,1308,802,
2056,-1157,-3259,-2827,-2685,-953,2052,3985,4961,1994,-1076,802,123,-336,922,2164,
3105,3792,4930,3584,-243,-2095,-2102,-1655,-1119,3151,3927,4139,5913,3375,1605,-413,
-1169,-644,995,3715,5138,5925,4243,3881,868,-405,-613,679,3479,5362,6693,3043,
1894,2557,1296,440,-158,1574,4301,5389,7071,7117,3850,1501,-262,-85,822,2095,
3958,6604,6407,6060,3159,-228,-112,-293,744,1315,2295,3333,4050,4054,1825,-756,
-1304,-1524,93,1759,2689,3599,4201,3560,1744,-555,-1794,-143,972,3383,4097,4166,
3942,3144,1983,147,-459,228,1909,3830,6284,6041,4644,3873,2519,444,-895,-166,
1925,4062,5647,5991,4652,3067,212,-1470,-1153,208,2777,4066,5350,5092,3329,451,
-702,-1628,-1759,139,1744,2847,4019,3356,1902,-490,-2854,-3275,-2820,-147,2233,4440,
4775,3294,2399,212,-2600,-2766,-1767,-474,2203,3043,3132,1728,81,-1315,-3931,-4390,
-2237,-521,1948,2203,825,926,-436,-3711,-6430,-5107,-4459,-2395,-895,-258,2141,-2407,
-1481,-2735,-4799,-5045,-3865,-193,1427,687,-1157,-3749,-4872,-5663,-5952,-6268,-5524,478,
3896,1485,-4648,-4648,-2033,-3699,-3476,-2650,-285,1659,1840,1547,810,-3248,-5620,-5439,
-4220,-3283,-2318,609,2156,613,212,-1223,-3067,-3082,-2719,320,2515,4332,5555,3892,
1134,-46,-316,-525,822,3175,4648,4910,4768,4054,2770,1377,845,1636,3259,5732,
6534,7136,6423,5258,4702,2596,1582,3109,4991,7186,8023,7935,6747,4343,3337,2430,
1018,802,1987,4359,5867,5358,4154,1146,401,-251,-320,-567,571,2017,2577,2785,
62,-3449,-4359,-4559,-3560,-2770,-1879,-737,-999,-1443,-3074,-5840,-7410,-6342,-5219,-3676,
-3333,-3020,-2997,-4035,-4968,-7545,-8664,-8938,-7738,-5296,-3746,-3476,-3564,-4170,-4937,-6750,
-7167,-6997,-6465,-4517,-2380,-2789,-4282,-4513,-5258,-5512,-6446,-6172,-3950,-2766,-613,-802,
-2145,-3379,-2662,-2361,-3067,-3530,-1832,-4,440,1624,521,-2156,-3217,-3634,-2928,-1690,
-1034,1420,2426,2160,1458,-633,-2276,-2762,-1339,494,2195,2299,2372,2268,1130,-498,
-1539,-1450,-960,721,1697,3124,2542,1558,1072,467,-208,-617,949,2415,4741,5180,
3607,2218,640,-432,-332,-906,-258,1960,4166,5578,4617,2912,1281,397,204,1084,
1875,2712,3888,4702,4166,2831,1022,77,629,1902,2951,3622,3692,3398,2804,1211,
-683,-1466,-309,1123,2025,2500,2523,2654,1547,833,-756,-1223,-262,1381,3275,4324,
4556,4262,3503,2033,393,-27,-46,1551,2989,3341,3495,3059,2287,1670,733,1358,
1666,2820,4964,4556,4108,3221,1963,1859,1184,2507,3607,5339,6851,7105,7175,6199,
4737,4131,4313,4991,6126,6943,7144,7699,6858,6126,5335,4529,4343,5238,6496,7433,
8413,9235,8444,7402,6426,5462,5084,5431,6716,7742,7885,7433,6438,5111,3294,2345,
2592,3657,5508,6110,6060,6087,4980,4004,3298,2465,3533,4498,5003,5192,4351,3464,
1933,671,239,216,891,1867,2893,3314,2700,972,-1624,-3576,-5362,-5138,-4721,-3919,
-2592,-1840,-2060,-2854,-3514,-4748,-4795,-4455,-3815,-3190,-2469,-3043,-3854,-4999,-6739,-7325,
-6527,-4444,-2924,-1196,-683,-1543,-2797,-4347,-5902,-6747,-6862,-6087,-4405,-3368,-2527,-2453,
-3182,-4031,-4324,-4725,-4305,-3695,-3047,-2546,-2353,-2523,-2932,-3803,-4540,-4027,-3506,-2465,
-1585,-1798,-2291,-2812,-3097,-3611,-3803,-3572,-2395,-1458,-729,-1107,-1566,-2588,-3433,-4131,
-4336,-3776,-3078,-2210,-2696,-3144,-3580,-4355,-4066,-4513,-4116,-3537,-2997,-2584,-2476,-2901,
-3630,-4764,-4837,-4652,-4791,-4247,-3533,-2500,-2442,-2349,-2449,-3510,-3344,-3854,-3726,-3661,
-4046,-3761,-3128,-3121,-2773,-3024,-2793,-2577,-2943,-3148,-3908,-3692,-3665,-3136,-2473,-2665,
-3140,-3055,-2966,-3344,-3595,-3213,-3032,-2492,-2087,-2430,-2554,-3834,-3591,-3429,-3433,-2966,
-3020,-2349,-1879,-2519,-3113,-3896,-4000,-4436,-3854,-3263,-3005,-2449,-2284,-2446,-2538,-3580,
-3483,-3198,-2388,-941,-721,-752,-756,-1173,-1377,-1693,-1682,-1227,-293,1026,1632,1423,
571,-482,-891,-1427,-1003,-528,123,852,1150,1196,598,-116,-945,-509,-332,-62,
1288,2257,2041,1755,771,-852,-1416,-1578,-486,733,1273,2361,2789,1636,1146,652,
185,598,1616,2619,3661,3711,3175,2160,1200,540,363,1327,2179,3279,3410,3819,
3229,2060,1339,876,903,1207,1736,2199,1794,1099,779,301,15,-247,231,968,
1774,2484,2430,1095,27,-1416,-1925,-1095,170,1736,2257,2677,2700,2017,899,-328,
-517,-760,147,1068,1408,444,-35,-633,-1408,-2326,-2743,-2561,-2276,-1643,-1038,-1123,
-1466,-1909,-2523,-3059,-2700,-2365,-1011,-590,-606,-521,-945,-1130,-1605,-1188,-463,177,
660,1018,1246,598,46,-521,-1393,-1393,-621,-50,239,579,112,-397,-906,-1605,
-2083,-2060,-1825,-1744,-1288,-1663,-1211,-1489,-1921,-1898,-1512,-1049,-532,351,231,-77,
-293,-964,-1366,-1636,-81,964,791,204,463,984,663,521,-193,-320,-613,-887,
-1034,-1304,-1747,-1589,-949,-328,-563,-1396,-1994,-2858,-2727,-1848,-1724,-2708,-2959,-2226,
-1751,-1655,-1543,-1458,-1555,-1389,-1180,-1153,-1207,-876,-864,-729,-386,251,378,-39,
46,-432,-525,-494,-289,-366,-471,-378,-312,243,536,262,-189,-123,-73,89,
-359,-687,-328,212,15,-490,-1180,-1153,-771,-621,-825,-2206,-2959,-2515,-1925,-1366,
-1624,-1801,-1578,-1358,-1875,-2507,-2561,-1867,-1798,-1246,-768,-957,-1288,-1315,-714,42,
100,-594,-582,50,1095,1454,1038,1107,1258,1821,2260,2496,2442,2862,3676,4004,
3965,4058,4459,4768,4725,4139,3815,3611,3348,4000,4590,4278,4112,4054,4154,4972,
4613,4721,4675,5393,6222,5998,5524,5439,5809,5971,5458,4610,4193,4120,4421,5528,
5246,4289,4170,4548,5443,5732,4999,3919,3452,3306,3927,3545,2677,2831,3105,3869,
3368,3425,3584,3580,3360,1994,984,609,1041,2133,2527,2901,3151,3364,3773,3638,
3205,2870,2484,2588,2600,2939,2662,2561,2685,3333,3429,2723,3101,3638,3830,4147,
3433,2048,964,1477,2141,2276,2492,2395,2962,3746,3665,2280,1882,1952,2172,2237,
2195,2422,3067,3792,3410,3263,2299,2584,3163,2901,2172,1308,1304,1909,2253,1234,
926,756,644,1666,2152,2068,1304,609,239,181,-397,-447,-405,-282,-262,170,
31,31,174,123,-123,-316,-216,-289,166,482,216,-370,-980,-1458,-1585,-1747,
-2060,-2453,-2492,-2403,-3063,-3495,-2758,-1443,-1150,-1601,-1821,-2303,-2199,-1354,-1578,-2696,
-3213,-3259,-2824,-2781,-2993,-3209,-3483,-2920,-2731,-2773,-3352,-3514,-3082,-2515,-2048,-2584,
-2797,-2777,-3298,-3105,-3113,-3356,-3634,-3815,-3344,-2708,-2635,-3198,-3036,-2534,-2739,-3194,
-2989,-2260,-1624,-1609,-2218,-2812,-2712,-2542,-2353,-2496,-2573,-2145,-1477,-791,-945,-987,
-987,-1038,-609,-1281,-2214,-910,-359,42,822,1065,860,19,81,-374,-852,-879,
-154,590,926,775,143,23,-8,382,378,104,-397,544,930,1497,1454,1038,
1520,1412,1666,1126,536,528,1061,1470,1439,945,687,1103,2137,2604,2569,2538,
2349,2746,2716,2268,1852,2168,2677,3784,3321,1898,1666,1400,2079,1574,1088,883,
1269,2098,2588,2164,1350,768,409,744,1231,1227,1215,1539,1863,1238,937,459,
648,764,999,903,1153,1639,2083,2068,1396,-85,-933,-737,-370,-764,-656,39,
621,876,532,-428,-1065,-339,517,748,189,-139,-189,621,216,-301,-579,-949,
359,1107,1281,633,-166,-204,-135,-498,-1701,-1200,-945,39,-46,-787,-1605,-1265,
-390,-409,-131,-729,-887,-305,525,1080,208,-598,-505,-35,85,-451,-625,436,
1520,1543,482,525,752,1393,1852,652,-166,-860,-868,-486,-899,-1018,-1940,-2114,
-1400,-717,-733,-1134,-58,625,1150,270,-845,-1728,-1416,-656,-644,-648,-876,-625,
-266,-332,-1014,-1736,-2060,-2052,-1169,-212,-1196,-945,-621,-1234,-1431,-1767,-2195,-1551,
-498,-694,-837,-1566,-1115,-860,-714,-1439,-1639,-540,849,1489,729,320,-382,297,
636,85,216,81,420,860,1111,-42,-683,-440,-235,424,177,15,-147,4,
548,-58,-1535,-2573,-1909,447,-73,-2442,-1072,243,737,-174,-1049,-2434,-2669,-2029,
-1049,-382,216,640,-301,-143,-744,-2650,-3595,-2878,-1466,-174,706,1134,289,-517,
-636,-1524,-2677,-3591,-2349,-1597,-964,-1026,-725,-1134,-2457,-2584,-2245,-2519,-3051,-1956,
-1246,-2056,-2959,-4100,-5377,-6546,-6685,-6696,-5705,-2569,-976,-729,-1234,-2581,-3938,-5026,
-5366,-5964,-6018,-5505,-3036,-1990,-2650,-3445,-4513,-4378,-4764,-4162,-3314,-3371,-3256,-2365,
-2766,-4640,-6353,-6407,-5489,-4502,-2746,-1663,-1531,-93,814,297,-1825,-3495,-3275,-2307,
-2446,-1339,174,123,652,552,-401,-814,-648,-89,949,906,771,1570,1327,-216,
-1562,-1832,-2206,-1643,-397,-409,-567,-455,139,-494,-1670,-2002,-1906,-1790,-208,1095,
2260,2102,2122,2577,1497,1516,1786,2920,3425,4228,5273,5871,5470,6145,5265,4467,
3668,2766,3557,2334,3051,3302,3445,2746,3564,4220,4733,3838,4004,5724,5265,4656,
3757,2249,1369,1354,1512,2311,3510,5327,6569,6311,4895,4579,4463,4625,5042,5466,
5489,5323,5632,6600,6068,5130,5416,5107,5261,5138,5315,4964,3688,3132,2847,1693,
1767,2338,2835,2812,3364,3410,2858,2735,2349,1493,-733,-1416,-1026,289,8,-62,
1516,1227,1161,1300,339,-806,-976,235,1057,-582,-1400,-1053,-1308,-2341,-2592,-3070,
-1882,-883,-143,266,-1404,-2862,-4023,-4513,-4232,-3981,-4274,-3981,-2993,-2037,-1786,-2569,
-3861,-3703,-3665,-4748,-4775,-4521,-3946,-3815,-3722,-4343,-5246,-5404,-4768,-4471,-4278,-4521,
-4085,-4108,-5238,-5597,-5748,-6006,-5778,-4664,-4667,-4829,-5022,-5296,-6033,-6889,-7325,-7769,
-7213,-5983,-3433,-1609,-1917,-2469,-2866,-3460,-3738,-4077,-3703,-3364,-3086,-2060,-1339,-2253,
-2893,-2908,-3040,-3487,-3468,-2233,-1115,-436,-517,-1018,-2160,-2511,-1585,-1474,-1423,-949,
440,1065,933,401,266,-856,-1200,-528,-262,343,1018,1466,1331,1084,243,-370,
-463,-305,933,2068,2646,2993,2357,1774,494,-96,228,1076,2156,3094,4039,3472,
2827,2538,1366,756,922,1373,2446,2978,3464,2858,1713,1350,1400,1431,914,1566,
2534,2330,2002,1971,1366,764,409,602,1612,2696,3553,4563,5061,3769,2932,1960,
2041,1547,2122,2739,3148,3259,3973,3719,2118,1917,1462,1288,1882,2446,2561,2646,
2642,2635,1979,1389,1454,1825,2118,2974,3028,3205,2631,1516,1014,58,258,741,
1416,2199,2025,2068,2152,1516,598,486,62,201,957,2353,1763,1940,1512,806,
305,85,428,471,1107,1697,1967,1103,-312,-1281,-1597,-937,-420,-93,972,910,
941,378,-1014,-2538,-3043,-3576,-3815,-2704,-1690,-687,-93,-1076,-1277,-1531,-2368,-1597,
-1420,-914,-417,-459,-752,-517,-1123,-1014,-1068,-883,-154,239,1273,1936,1339,613,
224,-69,-293,-181,-23,247,633,779,262,-467,-837,-1126,-417,85,532,706,
-143,-629,-1485,-2098,-2075,-1312,-1130,-494,-189,517,822,663,285,-193,-768,-887,
-386,-679,-945,-467,-201,-235,-802,-1007,-1300,-2002,-1921,-1836,-1952,-2037,-1925,-2125,
-2816,-3070,-2685,-1747,-1396,-170,-409,-1693,-3738,-5022,-5412,-5508,-4540,-3321,-1813,-660,
135,-293,-1678,-2735,-2341,-2446,-2754,-4093,-5015,-5061,-4046,-2885,-1840,-1493,-991,-386,
-459,201,-675,-1288,-1925,-2816,-4019,-4243,-3981,-3568,-1609,-251,85,316,972,957,
-135,-1049,-1720,-2264,-1898,-1944,-1624,-1786,-2125,-2191,-2087,-1936,-1593,-1342,-953,-46,
559,274,139,-413,-363,228,521,1246,1269,1543,1844,1474,1890,1389,1126,2118,
2295,2064,2322,2858,3144,3483,4228,3911,2827,2777,2507,1717,1431,1150,1844,1632,
860,505,440,687,1832,2565,2577,2014,1308,1643,1454,1261,2095,2546,2550,2461,
1624,1381,1285,1620,2014,2260,2276,2442,1655,764,-19,-933,-1072,-1589,-555,984,
2426,3371,2982,2835,2299,2376,1940,1558,1396,1825,2920,3911,3688,3209,3425,3379,
2530,2689,2581,2546,3209,3769,2739,2149,2334,1609,1690,1150,1805,2017,1767,1659,
1219,390,-467,-687,-949,-1088,-683,243,644,1065,667,23,-386,150,451,1416,
2507,3101,3009,2534,1342,-339,-1142,-1705,-2118,-1339,297,1014,1693,1832,1420,868,
339,50,-185,-27,150,748,729,351,316,-660,-1157,-1674,-1539,-752,-262,355,
656,-339,-1242,-1053,-1111,-1227,-1751,-2365,-1315,-1045,-972,-1466,-1987,-1936,-2476,-2330,
-1335,-663,-876,73,895,818,-501,-2033,-1825,-710,494,463,147,-174,-752,-1061,
-2095,-2264,-2461,-2060,-887,-378,-370,-459,-100,-220,482,1366,2214,2955,4378,5138,
4629,4914,4143,4185,4305,4891,5917,6345,7175,7283,6531,6160,5281,4521,4814,4324,
4459,4995,5886,7213,7294,7044,6446,5925,5385,4895,5867,5605,4498,3958,3738,3726,
3286,1744,1346,999,1080,486,640,366,609,-332,-1142,-1717,-3429,-3927,-3310,-3580,
-4613,-4953,-6176,-7364,-7942,-8004,-7676,-6916,-6075,-4868,-4910,-4918,-4791,-5261,-5489,-5447,
-4721,-4575,-4027,-4718,-4224,-4043,-4205,-3692,-3958,-4239,-3950,-3476,-3456,-3695,-3425,-3564,
-4104,-4756,-4895,-5528,-6006,-6133,-6230,-6723,-6592,-6812,-7229,-7641,-8656,-9346,-9138,-8926,
-8467,-8347,-8116,-8845,-8656,-8521,-8887,-7572,-6230,-5200,-4656,-3865,-4397,-4930,-5458,-4922,
-4143,-3842,-3097,-3163,-3121,-3067,-2878,-2314,-2638,-2870,-2600,-1273,-193,278,1292,1443,
2021,297,964,1659,1508,922,112,228,-1150,-590,-671,-2137,-2438,-3001,-3032,-1238,
528,760,-1315,-1254,-741,-363,96,-174,-609,-255,852,1385,-285,-401,212,-363,
1072,2955,3078,2712,2299,2392,2932,2446,1821,1250,2411,3402,3514,3742,3491,4972,
4243,3159,4043,4386,4914,6797,6820,6426,5975,5998,5717,4162,3942,3576,3742,5211,
6214,6268,6376,6018,6006,5493,5508,6168,6353,6689,5821,4035,3800,3564,3992,4799,
5508,6585,7491,7927,7634,6905,6376,5852,5532,6052,6419,6465,6631,7626,7113,4293,
3580,3356,3703,3321,3668,4567,3665,2905,1867,320,8,525,1508,2195,3101,3892,
2935,1929,1011,1018,1142,1782,1717,2106,2704,3252,3962,3684,2546,1246,328,170,
1416,1798,2681,2330,1998,2025,2608,2299,1740,2137,2492,2496,2959,2071,548,-201,
-467,-972,-2673,-3314,-2777,-2561,-2226,-1987,-2831,-4154,-4517,-4525,-5377,-6654,-6781,-6770,
-5331,-4529,-5169,-6025,-7148,-5825,-5805,-5582,-5628,-6446,-6916,-7371,-7383,-7433,-7152,-6558,
-6727,-6573,-5894,-5450,-4702,-4205,-3846,-4243,-4027,-3449,-2303,-2075,-2014,-1821,-2176,-1844,
-1651,-1909,-1963,-2658,-2781,-2658,-2604,-1790,-1593,-1389,-1458,-1458,-1998,-2588,-2384,-2349,
-2673,-2665,-2839,-2908,-2959,-2156,-2646,-3252,-4120,-4729,-4478,-4401,-4806,-4100,-2750,-3279,
-3545,-3819,-4031,-4309,-3703,-3873,-4297,-4652,-4764,-4201,-3915,-3576,-2596,-2615,-2264,-1258,
-1917,-2635,-3271,-2685,-2284,-2152,-2827,-3402,-3495,-3074,-2669,-2449,-1979,-1933,-1921,-1258,
-891,-1740,-2546,-2735,-2615,-2326,-2530,-2719,-2314,-1736,-370,729,895,498,617,204,
-112,-343,-293,-301,-270,1447,1871,1285,143,-625,85,667,2172,2264,1852,1389,
258,933,2125,1813,984,598,1782,3236,4135,4181,3719,3449,1717,1315,1030,903,
1296,1983,2523,2835,2739,2330,2731,2812,2434,2866,3286,2631,1759,2457,2932,2901,
3051,3398,3884,3973,4127,3761,3653,3815,4004,3869,2735,3209,4394,4895,5447,4760,
3229,3321,2581,2916,3317,3884,3896,3784,3915,4135,3977,3302,3090,2164,2129,2172,
2453,3252,3410,2669,1855,1821,2145,1751,1285,1157,999,1624,2002,2353,1863,1481,
1740,1952,2214,2237,2469,2812,2530,1636,2303,3078,3001,2905,2538,2793,2986,2446,
1736,552,-1227,-2033,-1740,-1339,-879,135,895,802,1138,752,1261,1524,910,999,
501,336,953,891,698,-482,-12,289,941,1944,1269,1558,1022,-397,-899,-926,
-760,-941,-532,505,957,1246,1663,1585,957,-964,-2176,-1979,-2095,-2064,-2939,-2785,
-1971,-1470,-1944,-2507,-2866,-2596,-1524,-833,-328,-1049,-1790,-2874,-3622,-3441,-2619,-2083,
-748,274,409,594,-1474,-3526,-5319,-6932,-7082,-6183,-3464,139,3383,4644,3749,933,
-2654,-4860,-6183,-7113,-5894,-3036,-420,675,135,-2010,-3950,-4887,-5366,-5493,-5694,-3649,
-1138,104,-85,-2168,-3877,-5042,-5778,-5786,-5724,-4162,-1832,-1493,-3020,-4278,-5539,-7094,
-7996,-6770,-5721,-3205,-1038,-339,-1720,-4455,-5840,-6789,-5423,-4046,-1207,351,613,625,
-1065,-3186,-4070,-4799,-5798,-6172,-4043,-1493,-262,-1238,-3599,-5142,-4876,-4899,-4640,-3981,
-2534,-181,930,31,-1053,-1601,-1898,-1987,-2029,-2326,-675,652,1331,154,-2854,-4498,
-4841,-3151,-1963,-490,1435,3325,4467,3773,1551,-741,-1281,-517,366,1373,2152,2260,
2638,2014,517,-112,-606,-208,1068,2766,4525,5651,4957,4891,4023,2719,1902,1593,
2781,5454,7024,6631,5111,3857,3283,3082,2662,1963,2893,5030,6781,6835,5358,3151,
2596,2507,1724,1512,3337,7013,8764,8810,7155,4737,4035,3668,3136,3028,4266,5925,
7715,7499,6974,6299,4301,3653,4027,5501,6720,8344,7858,7036,5435,3977,3398,2658,
2820,4378,6006,7194,7287,6276,4880,3078,2276,1593,1855,3171,5975,8320,7510,5906,
3911,2947,2326,1539,1774,3722,5991,6858,5987,4586,2685,1620,910,-39,-806,197,
3090,4698,3595,1913,-58,-544,-50,744,644,748,1682,1562,733,-517,-2291,-3545,
-3090,-2584,-1917,-498,-463,363,96,-953,-2808,-5234,-4656,-3379,-1547,-613,-667,-1161,
-2253,-3414,-5130,-6372,-6191,-4451,-2276,35,455,-220,-1092,-2179,-2519,-2716,-2592,-1574,
509,1863,1825,328,-1639,-3132,-3584,-3410,-2962,-2122,-760,856,1076,127,-1636,-3128,
-3209,-2106,-771,-42,1014,1524,1647,1512,390,-1555,-2716,-2253,-1038,289,1331,1582,
1231,1184,-104,-779,-1385,-1593,-336,960,1979,2712,2264,1740,1153,366,120,73,
949,2608,3530,3425,1960,498,-748,-1273,-953,262,1369,2395,3186,2662,1323,860,
339,189,239,-239,849,1902,3040,3178,1504,-255,-1832,-1562,-567,35,648,1690,
2677,2959,1231,-1123,-1755,-1393,-482,-31,343,814,633,733,-116,-1273,-2388,-2345,
-1582,-374,1022,737,424,289,174,-517,-702,-764,-297,1277,2469,2368,1323,706,
-428,-1223,-1304,-1165,112,1659,2893,3433,2546,1026,-193,-208,208,748,1095,1759,
2773,3337,3094,2935,2222,1967,1385,1585,2955,3526,3259,2577,2021,1416,1466,1562,
1524,1940,1952,2989,3001,1998,1454,1227,1647,1393,1038,1207,1068,1747,1674,1520,
1373,933,343,-15,845,1207,2253,2446,2168,1497,1304,968,494,185,-440,-690,
-1204,-964,-1003,-1755,-2419,-2962,-2762,-1979,-1277,-1107,-552,-733,-1049,-1088,-1242,-1292,
-1450,-2172,-1535,-204,1038,1150,756,204,-305,-1211,-1794,-1420,-841,478,1408,1250,
544,-474,-891,-1177,-1323,-1373,-1879,-1678,-1886,-1354,-1786,-2183,-2245,-2434,-2361,-2700,
-1821,-1551,-1165,-1501,-2380,-3132,-3398,-2812,-2299,-1898,-1636,-1771,-1242,-1408,-1709,-899,
-1068,-1524,-1809,-2129,-2546,-3136,-3483,-3989,-3622,-3776,-3263,-3329,-3607,-2527,-2608,-3290,
-3892,-4494,-3869,-4058,-4833,-4694,-4401,-4016,-3221,-2978,-3684,-4764,-4675,-4741,-4864,-4486,
-4679,-4428,-4297,-3395,-3622,-4687,-5466,-5400,-4185,-4178,-4706,-4498,-4093,-3545,-3410,-3375,
-3653,-4397,-4293,-3811,-3294,-2615,-2469,-1990,-1366,-1018,-1416,-1092,-879,-1180,-899,-872,
-1238,-864,-702,-1041,-2102,-2021,-1666,-1655,-1115,-613,-818,-258,-177,-640,-837,-883,
-960,-1331,-822,-382,-636,-1165,-1072,-1774,-1038,-1157,-1747,-868,-320,-174,177,552,
-158,-77,-208,-120,-652,-1520,-987,-413,-189,-139,-42,-177,-285,-432,-301,-243,
143,1018,1188,1126,1277,208,1041,2110,2527,3344,3842,4043,4340,3950,3263,2511,
2511,2959,2770,2739,3283,3256,3449,3167,2438,2179,1979,1994,891,706,822,744,
613,312,-170,-1636,-2129,-2253,-1801,-1238,-1273,-1242,-1138,-1385,-2133,-2604,-3113,-3715,
-2889,-2746,-2137,-1582,-1682,-2511,-3086,-3113,-2993,-2210,-1705,-1115,-679,-1138,-2168,-2970,
-3495,-3861,-3699,-3279,-2557,-1443,-1288,-2345,-3533,-3857,-4127,-4378,-3425,-2473,-1651,-1142,
-795,-1416,-1913,-2476,-2889,-2395,-1377,-1026,478,683,837,347,-1300,-1732,-1227,-625,
617,667,849,1269,1396,1049,760,-100,35,1234,2214,3082,3155,2777,2164,2075,
2430,2523,2422,2989,3545,4822,5150,4853,3626,2673,2492,3178,3348,4394,5107,5192,
5134,4945,4097,3341,2847,2982,2685,3884,5076,5532,5277,5092,4046,3483,3028,2692,
2600,3009,3618,3888,3499,2523,1080,-447,-532,428,1014,1612,1890,1909,1720,1003,
563,19,467,980,1366,795,586,933,-15,-131,39,-810,-1095,-879,-143,85,
798,694,343,-189,-123,-714,-409,-1053,-710,968,1138,1080,231,-432,-324,-347,
-424,-231,-12,652,463,-4,-787,-2561,-2797,-2064,-1404,-2384,-2021,108,1454,1782,
1173,-409,-1339,-972,197,1720,1485,1038,1720,262,-667,-1585,-2222,-1431,-1435,-594,
-802,-1130,-2330,-2696,-2665,-2442,-2102,-2716,-2307,-1288,-1346,-721,-849,-833,-1354,-1852,
-717,436,567,1859,2392,2785,2172,1169,185,-143,563,1906,1269,721,640,829,
1072,208,-613,444,525,359,872,841,2203,2515,3097,2222,1709,2338,3279,3672,
2851,2276,1913,1393,883,139,-224,-1038,-636,-737,-305,652,-201,-609,-312,-555,
-2172,-1389,-324,783,66,-289,-683,-2091,-4127,-2615,-1111,-2596,-3290,-3861,-2889,-2071,
-987,-2511,-2260,-1944,-2843,-1146,-980,-1643,-1369,-864,1848,1319,-1099,-1192,-285,201,
-694,-513,-876,-1720,-1801,-1774,-2368,-3530,-2700,-2203,-3298,-1967,-3067,-2322,-2245,-2376,
-2268,-1825,-2195,-2033,-1917,-752,-1443,-1678,-1717,-2870,-2114,-2071,-2326,-2511,-355,-949,
-860,-1265,-1393,-1219,-598,8,23,197,509,62,1026,1292,2511,2719,2569,3657,
3699,4100,4077,4475,4228,4351,4961,4367,4247,5196,4378,5578,6380,6893,7572,8479,
7969,7607,6970,6110,7121,5778,5123,5231,4494,5246,5088,4945,4760,4355,5234,5265,
5771,4964,4201,4031,3742,3989,4270,5011,5724,6465,6330,5913,5728,4772,5308,5547,
4328,3275,2820,2341,2793,2365,2665,2604,2442,2851,2947,3557,3460,3290,2912,2581,
2692,2488,2469,2021,2110,1998,2071,1678,1207,1011,552,42,-737,-1296,-1323,-336,
39,58,625,467,895,679,633,-54,135,791,976,555,-494,-876,-1369,-386,
-845,-312,104,158,1130,339,-987,-1801,-2511,-2827,-2716,-1933,-1072,-1238,-1470,-1138,
-802,-791,-1308,-1315,-1242,-1427,-1786,-1485,-1933,-2083,-2449,-2847,-3155,-2168,-1404,-694,
-914,-783,-1408,-2191,-2152,-3121,-3896,-3942,-3753,-3013,-3005,-2970,-3302,-3560,-4552,-4679,
-5115,-6176,-6388,-6145,-6083,-6785,-7152,-7329,-7638,-7545,-6951,-6299,-5659,-5840,-5250,-5454,
-5470,-5616,-6318,-6234,-5817,-5261,-4891,-3742,-3711,-3834,-3773,-4019,-4293,-4795,-4610,-4772,
-3884,-3028,-2943,-2962,-3163,-3364,-3055,-3302,-3591,-3283,-2264,-1879,-2241,-2789,-2874,-2750,
-3016,-2723,-2403,-1697,-2006,-2156,-2469,-2851,-3557,-3649,-3094,-2341,-2203,-1593,-1119,-714,
-679,-1150,-1362,-1960,-1825,-1555,-644,339,339,478,54,-683,-945,-278,-27,-35,
-405,-926,-471,-1177,-613,397,-239,-278,-818,-1007,-316,285,-270,-15,-725,-914,
-575,-270,374,1215,1967,2978,3449,2908,3070,1639,868,933,602,868,953,1790,
2129,1886,1400,671,451,918,1690,1967,1867,1759,1535,1292,112,-756,-1107,-1049,
-513,320,1157,1373,1234,1335,1381,1107,1593,1994,3016,3094,3090,2368,1709,1998,
1045,54,289,660,1030,2307,3028,3055,2276,1030,1335,964,1223,1400,1366,829,
1454,1242,1157,1281,864,1018,714,563,806,606,-347,-1508,-1582,-1805,-1585,-1666,
-1246,-351,-451,-413,-679,-1092,-671,-883,-899,-181,594,1427,1740,1501,339,285,
-89,31,-455,-621,-841,-31,822,1369,582,393,27,436,509,-174,204,158,
575,270,-486,-1431,-1061,-586,-31,23,108,135,509,764,162,224,-420,-1369,
-1497,-980,-582,-474,347,1088,1489,2014,2241,1786,1497,1474,1339,1312,1535,1045,
1177,1161,1358,1477,1485,1215,1547,1979,1543,802,120,498,-69,-262,-189,-174,
258,1516,2149,2469,2754,2581,2611,2881,2843,2569,2187,3067,4374,5003,5080,4289,
3935,3803,4062,4178,4664,4914,5354,5339,4760,4432,3719,4097,4178,4004,4961,4768,
4745,4313,3256,3016,2249,2434,2982,3136,3429,3584,3996,4066,4004,3225,2095,2442,
2133,2569,2870,2982,2565,2160,2858,2739,2600,2176,1651,1632,1967,1863,1381,768,
-548,-783,-270,-274,-23,-108,58,0,-270,-417,-721,-1481,-1990,-1477,-602,378,
1258,1520,945,228,-953,-2083,-1578,-1296,-617,278,463,305,166,-563,-768,-795,
12,1385,2033,2723,2168,1416,370,-181,-1003,-972,-220,-266,1014,806,540,73,
-660,-1300,-1744,-1497,-1902,-2017,-1462,-1670,-1184,-879,-1327,-2299,-3630,-3568,-2839,-1231,
548,1408,1335,-575,-1886,-2068,-2284,-976,463,2287,3406,2257,440,-1034,-2781,-3495,
-1948,228,2507,2847,1612,-1346,-4509,-6627,-6534,-5732,-4517,-2002,77,2912,2874,555,
-1940,-3800,-3823,-3105,-1840,-833,-174,633,1998,1014,-1404,-3711,-3977,-3221,-2075,-687,
177,841,548,-933,-3117,-5200,-6087,-5643,-2959,-764,316,899,-193,-2195,-5246,-7939,
-9535,-8583,-6160,-3352,-841,-1184,-3414,-5381,-6970,-7900,-8278,-7422,-4556,-1886,-89,-154,
-1242,-3503,-4988,-5373,-4629,-2631,-906,1682,2773,1481,-1192,-3800,-4016,-3526,-2253,-1014,
694,2176,2920,2955,1041,-1952,-4367,-3167,-1369,-35,1003,2365,2920,1836,567,-910,
-1755,-1790,-717,1886,3796,3873,3888,3491,2041,841,185,1273,2731,5042,7491,7557,
6318,4394,3533,1848,355,289,2507,5381,7179,7213,5883,3634,1420,625,1327,1697,
2449,4370,6180,5362,3306,1123,845,1196,1454,3090,4575,6006,6276,5505,3495,694,
-1481,-1558,-201,1227,2538,4586,6180,5794,3757,1084,-829,-1231,-69,2237,3414,2808,
2125,1944,1632,-293,-899,73,1875,3638,5011,5566,4058,2565,694,-748,-2226,-2623,
-571,3128,5389,4671,3097,1555,309,-1396,-1520,-1543,-1346,-185,2168,3244,1474,-798,
-1693,-1798,-1454,-471,806,1840,2349,1693,31,-1327,-2500,-2075,-478,1030,1898,3182,
4397,4085,2669,42,-1740,-2901,-2986,-1474,706,2237,3209,3402,1933,27,-1840,-2245,
-1647,-1705,-702,629,852,-143,-1007,-1366,-1855,-2650,-1848,1234,3888,4876,4336,2839,
972,-1944,-2372,-2901,-2160,285,2442,4320,3167,1555,278,-501,-482,-930,-594,1265,
2588,2824,1933,914,-444,-1061,-467,440,933,1632,2843,2110,409,-2982,-4941,-5929,
-5771,-3753,-2187,-771,255,1427,721,-544,-2619,-3981,-3904,-2025,-818,420,1084,879,
-293,-2399,-3406,-3425,-2191,-270,1821,1948,231,-1088,-2523,-4532,-6982,-7541,-5686,-3140,
-606,386,417,-748,-2847,-4154,-5906,-6380,-5937,-3715,-945,-143,-332,-1994,-3522,-3719,
-3113,-2272,-1396,-1354,-1231,-675,-1300,-2195,-2746,-3171,-2835,-2561,-1840,120,1740,3286,
3896,2970,513,-2322,-3707,-4016,-3919,-3738,-2415,-1265,-1200,-2079,-3144,-3981,-4837,-4964,
-4378,-4340,-3969,-3456,-3491,-4058,-4748,-5292,-4154,-2592,-1288,-197,62,-93,-1146,-2905,
-4737,-5948,-6133,-4787,-2928,-1624,-833,-2068,-3190,-3553,-4289,-4802,-4282,-2966,-2006,-883,
-498,-528,-1095,-1701,-1963,-2029,-964,-31,806,2615,3240,2974,1057,-1219,-2484,-2326,
-1219,231,1809,3005,3958,3892,1732,-436,-1508,-1219,-127,336,756,1369,1474,1447,
868,-127,-1173,-382,1447,1890,2388,2075,899,-170,-598,-906,-282,1369,2824,4000,
3310,2426,2222,1720,1566,1323,864,1659,2881,4108,4683,3865,3090,2322,1790,2068,
2449,2851,4023,5497,6014,5026,3645,2557,2388,3063,3719,4536,4953,5898,6889,6145,
4633,2997,2480,3321,4397,5466,5539,5728,6064,5944,4957,3965,3248,4478,5493,5670,
5080,4494,4664,4170,3344,2044,1813,2473,4097,4583,4494,3591,2461,2172,1296,-19,
-675,104,1339,2492,2372,2156,1157,-116,-1053,-1798,-2465,-2349,-2002,-1801,-1836,-2831,
-3634,-4143,-4575,-4548,-4116,-3854,-4621,-4243,-3753,-3553,-5184,-7256,-7858,-8074,-7155,-5836,
-5416,-4224,-3020,-3495,-4016,-5346,-5952,-5188,-3699,-2503,-2118,-2164,-1740,-1547,-2357,-3437,
-3599,-2534,-1593,-4,563,185,-27,-1003,-1886,-2338,-2746,-1863,216,1790,2407,2785,
1890,845,243,23,235,370,698,1034,2064,1821,1076,120,-517,-756,-177,62,
879,752,1319,1477,204,-710,-1582,-906,174,706,972,1894,1979,1643,521,-1416,
-2222,-2935,-2349,-1103,-1142,-1053,-1068,-1161,-1381,-2692,-3159,-2893,-1805,-625,-1119,-1670,
-1979,-2060,-2021,-3009,-3927,-4517,-3094,-2044,-1238,-1153,-1489,-2129,-2820,-3259,-3630,-3919,
-3576,-2719,-2071,-1215,-1520,-1539,-1809,-2658,-3036,-2847,-2326,-2064,-1933,-1971,-2457,-3379,
-4120,-3927,-4316,-3715,-3564,-3541,-2762,-2716,-3549,-4741,-5647,-6129,-5219,-4413,-3479,-2901,
-2511,-1535,-2214,-3290,-4536,-5011,-3908,-2361,-2106,-1767,-1470,-1493,-1898,-2719,-3560,-3437,
-2662,-856,382,980,1111,1285,602,220,-636,-1277,-285,984,2669,3121,3117,3128,
2878,2581,2476,2368,3043,4089,4606,5042,5416,4363,4189,4382,4378,5385,5242,5613,
6226,6889,6519,5130,4100,3229,3024,3310,4351,5339,5910,6858,6642,5462,3992,3283,
3371,3522,4108,4320,4513,4667,5377,4556,3803,3387,2820,3217,3202,2827,3009,2619,
2789,2284,899,582,1277,1666,2993,3537,3614,3271,3040,2638,2071,1061,532,1624,
2187,2916,2839,2739,2654,1655,1196,945,1589,1898,2770,3510,3522,3240,2800,2426,
2195,2573,2488,2415,3360,3514,3946,2592,906,-143,8,752,1250,2145,2870,4120,
4178,3275,2260,1196,1092,1616,2527,2569,3167,3661,3425,2750,1377,166,370,1493,
2523,2978,2789,2912,2596,1605,324,116,305,1150,2546,3553,3734,3641,2851,1728,
1450,702,174,459,922,1489,760,501,-320,-876,-1169,-478,258,883,1782,2399,
2511,1528,683,-779,-1389,-945,-409,424,552,1304,1014,-174,-976,-1774,-2542,-1813,
-1624,-640,77,644,625,-706,-1836,-1828,-2160,-1813,-1570,-764,-833,-1281,-1319,-1300,
-1929,-2966,-3294,-3657,-3360,-2935,-2530,-3256,-3692,-3946,-4926,-5782,-5740,-4652,-4058,-3171,
-3040,-3240,-3715,-4158,-4158,-4590,-4077,-3958,-3364,-3240,-3314,-2935,-3032,-3040,-3557,-4135,
-3761,-3503,-3221,-2561,-2237,-2021,-3070,-3680,-4232,-4525,-4621,-4617,-4467,-4625,-3468,-3923,
-3996,-4729,-5616,-5597,-5466,-4575,-4347,-4556,-4085,-4255,-4478,-5177,-5435,-5686,-4590,-4652,
-4455,-4097,-4625,-4853,-5844,-6453,-6488,-6276,-5462,-4567,-3564,-3036,-2746,-2808,-3368,-3923,
-3996,-3896,-3360,-2681,-2241,-2002,-1327,-1065,-1350,-2075,-2172,-2218,-1574,-891,-710,-420,
-625,-1447,-1431,-1219,-567,-177,166,744,1204,1740,1582,964,586,417,1034,1385,
1250,1489,2484,2943,3263,2939,3178,3101,3757,4043,4189,4679,4648,5126,5636,4694,
4343,4421,4232,5505,5917,6523,7128,6693,6519,5547,5022,5103,5366,6110,6677,6878,
6866,6083,5366,4309,3634,3024,3205,3823,4806,5354,5960,6133,6137,6156,5709,5227,
5508,5543,5848,5775,6064,6253,5848,4980,4883,4826,5331,5925,6423,6596,6199,5844,
4934,4162,3614,3375,3094,3333,3792,3576,3800,3155,2916,2419,1732,1620,1281,1068,
1373,1431,1300,486,177,-309,-255,328,451,845,1165,1177,845,598,-687,-872,
-1026,-999,-193,93,278,602,-27,-270,-301,-405,177,131,733,957,617,721,
46,-1261,-1142,-1539,-798,-879,-478,-27,-378,-652,-1084,-1134,-1558,-795,-444,-309,
-181,305,363,216,-212,-540,-860,170,413,984,1944,2453,3414,2858,2943,2233,
1879,2137,2052,1813,1605,1458,1153,1003,891,791,806,976,1531,1813,1593,1701,
1215,775,559,-62,328,710,933,1211,1254,1431,1786,1258,544,243,-46,-528,
-648,-725,-729,-872,-899,-1489,-1836,-1979,-2133,-2071,-1767,-1605,-1501,-744,-1578,-1396,
-1790,-2492,-2330,-1620,-1007,-1801,-1450,-960,-1512,-1184,-1412,-1543,-1350,-1485,-1501,-1863,
-1551,-2299,-2129,-2149,-2492,-2156,-2129,-2044,-1859,-1169,-918,-1011,-1605,-1805,-2125,-1759,
-1632,-1412,-1288,-860,-702,-1204,-1632,-2299,-1670,-602,-316,-359,208,-69,-185,-451,
-891,-1261,-710,-505,-613,-1026,-1558,-1828,-1709,-1643,-1782,-2014,-1450,-1593,-1223,-741,
-1192,-945,-906,-1404,-1898,-1817,-2021,-2581,-2257,-2257,-1913,-1898,-2507,-2523,-2276,-2773,
-2928,-2357,-2561,-2295,-2276,-2357,-2488,-3090,-3182,-3155,-3202,-2770,-2542,-2345,-1963,-2118,
-2214,-2542,-2584,-2696,-3236,-3364,-3398,-3171,-3314,-3449,-3344,-3070,-2781,-2160,-2253,-1840,
-1674,-1844,-1312,-852,-1196,-1636,-1643,-1377,-976,-899,-420,-1335,-1705,-1906,-2357,-2800,
-3259,-3321,-3097,-2781,-3194,-3344,-3753,-3923,-3927,-4266,-4135,-4509,-4147,-3398,-3155,-2689,
-3082,-3140,-2986,-3059,-2530,-2565,-2561,-2546,-2847,-2858,-2843,-3464,-3375,-3537,-3410,-3117,
-3167,-3317,-2955,-2812,-2955,-3040,-2708,-2797,-2287,-2376,-2446,-1940,-1690,-1335,-744,-297,
-347,-181,-791,-1038,-1165,-1539,-1231,-1663,-1867,-1458,-1497,-837,-123,-644,-1068,-1501,
-945,-586,-193,-694,-899,-316,-706,-806,-621,-613,-85,-147,343,336,393,590,
791,1420,1562,1755,1663,1906,2422,2272,2827,2619,2473,3036,2708,2970,2727,2596,
2434,2017,2206,2010,2191,2465,2430,2997,2928,2353,2584,2731,2716,2272,2241,2102,
2368,2311,2056,1620,1150,1840,2515,3144,3159,3379,2484,1867,1304,876,1126,1574,
1771,1963,1381,1130,1393,910,1443,1061,1686,2068,2689,2947,3051,2619,2422,2114,
2295,2388,2870,3248,3410,3900,3672,2955,2137,2102,2503,3425,4189,4640,4941,4988,
5069,4675,4008,3314,3479,3884,4721,5038,4949,4988,5443,5532,5219,4756,4478,4988,
5767,5975,5589,5354,4783,5026,4629,4421,4841,5261,5601,5844,5030,4309,3225,3082,
2924,2334,2662,1859,2014,2426,2156,2276,1794,1439,1227,559,-66,-104,258,1373,
1481,1427,1238,1153,1261,1531,1674,1277,663,-370,-968,-1909,-2453,-3136,-2592,-1933,
-347,748,89,-964,-3892,-6365,-7750,-8278,-7707,-5242,-2600,-471,-471,-1404,-2808,-4891,
-5717,-5717,-4440,-3395,-2523,-1362,-1030,-980,-1196,-1940,-1909,-2253,-1998,-1944,-1300,-247,
-552,-1177,-3148,-4637,-4818,-4644,-3375,-1709,-463,501,154,-1431,-3460,-5072,-5620,-5142,
-4174,-2604,-1134,-860,-625,-1844,-3198,-4185,-4278,-3580,-2611,-2287,-1871,-2060,-2916,-3726,
-5180,-5285,-4212,-2307,239,1188,1493,787,-189,-1011,-1809,-2276,-1913,-706,1651,2689,
3236,2901,1528,432,-501,-2237,-2168,-1566,324,2056,2422,2611,1358,-15,-482,-1281,
-1095,-54,1022,3051,3510,3171,1890,220,193,247,771,2318,4016,5485,6060,5076,
3352,1466,795,1207,2527,4259,5967,6959,6696,6338,4552,3225,2214,3514,4775,5242,
5651,5732,4922,4459,3726,3020,3070,3584,5115,5998,6237,6056,4964,3433,2789,2168,
1686,2422,3317,4124,5030,5354,4671,3931,3746,2800,3167,4054,4814,5173,4529,3614,
2989,1778,953,1030,2052,3140,4181,4540,3888,2029,459,-741,-1759,-2164,-1304,-922,
-509,-247,-23,-960,-1886,-2284,-2461,-1836,-1041,-582,-783,-1597,-2689,-3016,-3445,-2858,
-2071,-914,505,544,127,-802,-1998,-2773,-2889,-3005,-1852,-725,633,1589,1080,-933,
-2777,-3753,-4120,-3522,-3229,-2091,-1161,-675,-1327,-2665,-4178,-3958,-3078,-2692,-1238,-1315,
-714,-424,-1589,-2303,-3969,-3938,-3070,-1211,428,945,918,1088,224,-752,-2349,-3649,
-3213,-2257,-1196,-1701,-1389,-617,640,247,-374,-825,-968,-1180,-806,-710,-1427,-1547,
-2033,-2168,-2527,-3167,-2681,-1331,-428,-170,-571,-1462,-2145,-2083,-2260,-2449,-1828,-883,
73,428,181,-116,-127,-177,143,428,401,54,710,964,1041,1817,1238,1501,
2079,2380,2480,2422,2627,3155,2808,2689,2438,2692,3445,3873,4046,2924,3418,2689,
2569,3286,2642,2843,2538,1879,1782,2122,2314,1728,1582,1987,1277,320,359,258,
89,-309,-498,-721,-741,-255,-27,54,-802,-1628,-2017,-2017,-2083,-2446,-2272,-1474,
-1362,-1315,-1481,-1894,-2322,-2295,-2326,-3456,-3761,-2689,-930,-77,-710,-1917,-3352,-3965,
-3819,-2924,-2650,-1994,-1169,-1528,-2334,-3140,-4579,-5605,-5103,-4721,-4289,-4255,-3580,-3144,
-3283,-4073,-4698,-5173,-5481,-5026,-4725,-4868,-4505,-3695,-3622,-4016,-5026,-5578,-5350,-4972,
-3711,-2943,-2835,-2129,-2079,-2959,-3734,-4181,-3962,-2750,-1728,-1983,-2750,-3827,-4012,-5192,
-6145,-6882,-6600,-5408,-3861,-3780,-5315,-6102,-7036,-7260,-7128,-7044,-6396,-6230,-5165,-3877,
-4178,-4347,-4864,-6214,-6149,-5894,-5863,-5346,-4741,-3950,-3819,-4351,-5057,-6122,-6858,-5929,
-4421,-3950,-4043,-3950,-3402,-3749,-4640,-5767,-7051,-6500,-5331,-4282,-3240,-2500,-2272,-2021,
-2820,-4756,-5651,-4745,-2654,-2102,-2692,-3209,-3013,-3719,-4270,-4926,-5748,-4185,-2199,-1273,
-2214,-2503,-2480,-2758,-2847,-3688,-3680,-1431,710,1890,1859,378,-644,-1153,-1285,-914,
-744,-216,1092,2149,2152,2172,933,694,1520,2152,2762,2978,3830,4787,5177,4679,
2669,1068,1254,2129,3476,4752,4853,4833,3865,3425,2438,2183,2399,2974,4232,4571,
4779,4953,4598,3742,2511,1126,586,748,2696,4637,5076,5022,4274,3213,2060,1825,
2515,2916,4023,4806,4926,4968,4683,3857,3568,3429,3410,3182,3368,4316,3472,2928,
2758,1288,540,625,1319,1944,3047,4390,4772,4571,3800,2253,1736,2473,3653,4625,
5161,5435,5188,5169,4478,2912,1767,1871,2827,3472,4482,5400,5898,5570,5146,4212,
4085,4289,4760,6284,6824,6357,5871,5092,4351,4401,3857,3726,4598,5678,7098,7564,
6554,4637,3094,2203,1840,2260,2962,4127,5061,5304,4995,3634,2889,2685,2581,3433,
4212,4891,5701,5207,4189,2257,559,274,980,1543,2372,3086,4066,4077,2689,1971,
-247,-1956,-2372,-2179,-1979,-1898,-1103,-984,-1350,-1925,-1771,-710,413,741,1277,941,
-266,-1068,-3105,-4413,-5578,-5991,-5308,-4278,-1728,258,1265,1385,69,-1115,-3040,-4988,
-5215,-5169,-4297,-3128,-2862,-2507,-2187,-1821,-2214,-1281,366,1747,2403,1767,309,-1474,
-2611,-3267,-2646,-2176,-883,779,1836,2365,1304,312,-1520,-2816,-2658,-2002,-1273,-339,
802,486,135,-949,-1462,-1886,-1813,-1041,-274,1238,2071,2033,1566,463,-721,-949,
-66,1180,2160,3356,3962,3545,2962,2299,2469,2955,3140,4081,4660,4741,3996,2912,
1666,679,297,1593,3414,4683,5994,6315,4849,2935,1435,798,501,972,1663,2206,
3584,3410,2993,1813,771,1107,1732,2384,2935,3591,4328,3603,2118,1211,444,463,
1281,1520,957,710,324,-690,-1940,-2982,-3190,-3124,-2523,-2133,-1493,-1744,-2642,-3113,
-4313,-5377,-6014,-5497,-3962,-2380,-1350,-1211,-2372,-3703,-4413,-4463,-3649,-3302,-2152,-1319,
-876,-1200,-1582,-2241,-1967,-2365,-1817,-1092,-1192,-1524,-1558,-1651,-2353,-2577,-3128,-2449,
-1840,-1593,-914,-679,-208,-19,-748,-1296,-1763,-1852,-1886,-1979,-1404,-1126,-374,123,
73,-4,-258,-552,-906,-698,-289,216,355,35,-451,-359,-197,-158,4,417,
1358,1427,1994,2237,2372,1832,1886,953,571,1223,899,1238,1720,941,741,555,
243,224,517,1142,2010,2939,3553,2993,2654,2368,2122,2407,3040,3560,4162,4679,
4602,3248,2233,1466,1277,2125,2854,3626,4806,4953,4428,3680,2361,1265,1246,1566,
2484,3263,3422,2827,1817,1038,687,447,54,208,355,629,609,382,-312,-413,
-779,-841,-436,436,760,775,436,27,-127,-501,-1126,-1092,-498,19,694,860,
316,-339,-1030,-1659,-2415,-2322,-2446,-1879,-1435,-1774,-2218,-3043,-3263,-3422,-2901,-2546,
-2604,-1898,-1095,-1593,-2349,-3441,-3753,-4012,-3861,-2646,-2461,-1705,-1161,-679,-1358,-1859,
-2476,-2962,-3148,-2623,-1566,-714,-201,-77,301,-420,-1431,-1327,-343,351,1242,1439,
1296,1169,714,177,-1041,-914,-625,212,903,806,1180,1393,1053,127,-274,-501,
-58,671,949,933,239,-567,-964,-428,-328,636,1084,2133,2773,2303,1628,58,
-1099,-1825,-1292,-613,690,1867,2191,2719,2627,1983,675,-393,-837,-509,-162,104,
636,1524,2268,2291,825,-197,96,324,1057,1007,621,228,-4,-432,-467,-513,
-243,-262,-108,-663,-1400,-1852,-2824,-3121,-3695,-3587,-3522,-2797,-2415,-2511,-2700,-4043,
-3726,-3989,-4120,-5223,-5578,-5636,-5099,-4235,-4718,-4937,-5516,-5508,-5192,-5724,-5775,-6257,
-5821,-5802,-5717,-5207,-5559,-6129,-5917,-5728,-5593,-5875,-6295,-5562,-5508,-5670,-5856,-6195,
-5011,-4305,-3595,-3927,-4482,-4903,-4961,-5748,-6338,-6627,-6257,-5130,-5022,-4235,-3680,-3259,
-2947,-3032,-3074,-2966,-2723,-1933,-1416,-525,-39,-702,-1300,-1504,-1736,-2338,-1574,-1612,
-1300,-1346,-1041,-625,-779,-552,-444,-54,8,833,1416,2149,2627,2334,2191,1258,
609,428,1111,1740,2515,3418,4077,3811,3279,2484,1250,2330,2361,2534,3109,3232,
3236,3302,3082,2376,1990,1747,1774,1840,2665,2453,2129,1940,1003,-177,-451,432,
1231,1906,2044,1867,1227,903,201,-93,355,-374,-77,201,359,-62,162,-440,
-1277,-1103,-825,-652,-922,-127,409,656,494,228,-849,-1065,-320,-42,370,-19,
228,312,-737,-1092,-995,-829,-795,-768,-1215,-1103,-710,27,39,-845,-1207,-744,
-505,-733,-251,-12,-12,39,-343,-417,-77,660,1971,2754,2800,2758,2766,2897,
2052,1728,1300,633,440,424,999,459,586,579,239,177,62,725,1389,1771,
2102,1740,2006,1794,972,687,629,1389,2071,2642,3128,3371,3954,3310,2619,2237,
1825,2635,2554,2978,3059,2187,2276,1705,1740,895,1173,1886,2442,2889,2924,2635,
1774,1470,945,548,486,444,1450,1651,2546,3595,2901,2145,2075,1431,1123,1531,
1963,2199,2060,1732,1790,1022,459,930,1111,1296,1852,2272,2962,2168,1944,1373,
725,675,833,1728,1030,1477,1049,991,968,96,100,-444,490,1153,1045,1477,
814,837,-224,-1666,-1960,-2253,-1906,-710,66,413,-131,-579,-957,-1628,-1863,-2303,
-2530,-2453,-1975,-2392,-2449,-2515,-2415,-2249,-2407,-2152,-2623,-2766,-3055,-3175,-3950,-4698,
-5308,-5678,-5126,-4957,-4903,-4355,-4417,-3595,-3368,-4116,-5458,-6519,-5763,-5609,-4991,-4370,
-3692,-3094,-3074,-4340,-4822,-5204,-4880,-4266,-3275,-3337,-3645,-4104,-5165,-5755,-6411,-5933,
-4729,-4235,-2658,-2295,-1512,-1616,-2438,-1994,-2326,-2384,-1520,-621,-19,69,-903,-987,
-1258,-1412,-324,147,363,683,1323,1504,1489,721,31,-123,-4,459,231,675,
1315,1223,1782,2122,1701,1693,2125,3900,4910,5277,5566,5817,5512,4610,3796,3626,
3830,4232,5755,6473,6280,6322,6187,4937,4228,3869,4104,5369,5069,5555,4714,3472,
2982,2820,2723,2635,3715,4451,4984,4853,4756,4104,2723,1894,1095,463,671,1558,
2407,2295,2172,2079,1080,-332,-714,-575,-814,23,802,1362,1616,1103,879,810,
23,486,1771,1601,2052,2299,2206,220,-1246,-1990,-2496,-2160,-957,1134,1825,1821,
1516,980,-729,-1813,-2341,-2318,-1246,-1003,582,1173,336,-158,-1821,-2592,-3047,-2700,
-2253,-2276,-2322,-2912,-3788,-3591,-3854,-3989,-3495,-2727,-1458,-1366,-586,-575,-1169,-2384,
-4467,-4151,-3703,-3121,-2627,-1180,-1389,-2160,-1200,-1682,-2619,-3101,-2203,-1497,-1778,-1285,
-1612,-2473,-2905,-2800,-2199,-1308,-1119,139,845,440,316,737,1150,559,953,2476,
2446,1852,1636,976,1173,397,262,1107,1007,2010,3302,3526,2561,1092,652,93,
-228,-359,-667,-23,756,1466,1331,1011,1092,1458,1655,1300,320,390,1076,1007,
1007,-656,-829,-671,-567,-42,787,1443,2037,2758,2237,293,-2264,-3151,-2804,-2654,
-2311,-1801,-420,1362,1759,1898,1443,-212,-957,-1558,-1339,-1547,-968,1053,1520,1489,
814,455,-108,154,-204,89,293,-235,104,177,-914,-2079,-2893,-2014,-1285,-255,
710,1327,544,-351,-714,-1929,-2314,-3229,-2912,-1836,-957,-582,-613,-856,-1871,-2916,
-3040,-3279,-3923,-3144,-2642,-2141,-2812,-3757,-4405,-4332,-4513,-5393,-4775,-3800,-3317,-3283,
-3811,-4610,-6006,-6338,-5979,-6619,-6685,-5651,-4170,-3236,-3325,-3533,-4278,-5265,-5227,-4660,
-4721,-4124,-3495,-2611,-2854,-3622,-4016,-4513,-3599,-2550,-1412,-930,-482,220,575,-54,
-764,-899,-46,544,1072,1651,1393,1929,2446,2064,2411,2527,2766,3348,3738,4656,
4008,4131,4907,4760,4667,4613,3985,4988,5593,5493,6002,5859,6160,5485,5254,5404,
5300,5273,6237,7310,7638,7387,6507,5948,5026,5184,5477,5713,6203,7028,7858,7059,
6002,5450,5373,5211,4899,5223,5443,6068,5694,5153,5072,3449,3495,3491,4162,4478,
4922,5667,5948,5481,4806,3884,4058,4521,4783,5913,6295,5678,5153,4494,3668,2534,
2052,2631,3113,4004,4289,3977,3020,2064,1412,768,31,-359,150,860,1292,1099,
320,262,-81,-660,-405,521,980,1512,1663,1319,85,-910,-1489,-636,-135,1115,
2623,3263,3433,2469,1632,567,-158,-147,960,1798,2268,2442,2797,1740,328,-328,
-771,-1269,-636,555,1138,1315,552,-405,-1443,-1844,-2542,-1971,-825,343,-255,-359,
-814,-2334,-2557,-2762,-2820,-1713,-1161,-374,116,-181,-876,-1767,-2611,-3209,-2542,-1589,
-609,181,525,521,166,-949,-1416,-1744,-1528,-1300,-1026,-131,-216,-891,-2156,-3371,
-3765,-3830,-3209,-2530,-1933,-1732,-1582,-1979,-2565,-3977,-4070,-3290,-1909,-1153,-212,162,
204,-39,-1053,-1188,-1493,-744,806,1836,2287,2970,3302,2908,1690,1107,525,424,
1038,1682,2361,2187,1663,1427,872,-42,-405,282,1408,1960,1312,1420,829,-447,
-471,-262,-143,760,1447,2280,3151,3094,2974,2322,1717,1346,1447,1952,2326,3121,
3391,2731,2299,1720,1296,1038,1443,1620,2851,2897,2002,1489,517,-208,-567,-170,
413,1277,1663,1894,1072,914,733,-12,-235,559,1111,1960,2218,2249,2210,1180,
1331,706,980,980,1211,1277,1913,1940,1582,1285,910,714,201,305,1018,1369,
2276,2095,1547,1234,729,513,170,444,1308,1258,2133,2206,1956,1196,104,609,
555,1161,2110,2746,3074,2804,2176,872,-58,-355,-42,505,1138,1651,2106,1855,
1323,447,-374,-895,-312,856,1331,1477,1570,980,228,-235,-563,-663,-359,382,
872,679,-282,-864,-1701,-2064,-2793,-2878,-2608,-1771,-1288,-1701,-2284,-2847,-3333,-3765,
-3618,-3992,-3977,-2908,-2627,-2515,-3094,-3923,-4347,-4305,-4367,-4116,-3653,-3861,-3472,-3877,
-4922,-5551,-6141,-5778,-5300,-5273,-4775,-4359,-4224,-4289,-5184,-6207,-6820,-7325,-6747,-6334,
-6106,-5682,-5555,-5682,-5890,-6187,-6531,-7009,-6199,-5886,-5200,-5366,-5389,-4926,-5061,-5605,
-5200,-5069,-5381,-4853,-4845,-5119,-5593,-6064,-6785,-6565,-6272,-5315,-5231,-4872,-4189,-4401,
-5312,-5620,-5670,-5921,-5423,-5119,-5458,-5470,-5099,-4475,-4586,-5435,-5813,-5755,-5655,-5690,
-5362,-5528,-5786,-5655,-5273,-4988,-5061,-4934,-4324,-3769,-2746,-3001,-2739,-2191,-2457,-2577,
-2785,-2750,-2592,-1736,-1219,-663,-509,-621,-787,-405,-1269,-1520,-829,-640,35,432,
413,285,-143,382,710,451,62,96,582,1126,1007,663,918,1150,1381,2025,
1952,2368,3043,3279,4043,3981,3796,4247,4556,4706,4918,4849,4656,4482,5053,4451,
3992,3719,3576,4093,3827,3244,3881,4185,3703,3688,3175,2689,2947,3580,3935,3819,
3286,2743,2511,2924,3063,3468,3321,2615,3240,3371,2916,2916,2419,1825,2179,2241,
2415,3009,3537,3591,2970,2920,2758,2677,2608,2804,2758,2041,1863,2388,1751,1169,
864,733,444,282,374,-312,-305,-444,93,285,-139,-409,-586,-771,-1300,-1585,
-1929,-1724,-1489,-1979,-1921,-1736,-1277,-922,-798,-77,-444,-760,-494,-586,-552,-428,
-779,-768,-1269,-1597,-1396,-1474,-895,-783,-1188,-1053,-1111,-1068,93,35,39,-548,
-744,-316,104,413,602,-46,-270,-174,-567,-328,62,289,528,706,737,644,
181,285,189,12,316,324,77,640,876,937,1254,1462,1616,1801,1717,1786,
1435,1917,1369,725,517,-108,231,332,582,463,370,312,432,359,170,-255,
-1057,-2037,-2438,-2353,-2168,-1987,-1489,-1701,-1840,-1736,-2125,-2087,-1501,-1828,-2345,-2357,
-2762,-3094,-2935,-2469,-2214,-1674,-1470,-1242,-945,-1254,-945,-1177,-1940,-1593,-1535,-1385,
-494,201,19,-185,-575,-845,-266,-181,312,-62,-216,-444,-351,-775,-544,-96,
-540,-351,-760,-687,-733,-509,-347,-112,-1238,-1990,-2249,-2530,-2260,-2137,-1767,-933,
-779,-116,66,-158,-100,-258,-945,-1817,-1609,-1285,-1072,-804,-1421,-1429,-1556,-1510,
-704,-121,-341,-299,-1033,-1625,-1955,-2010,-1766,-1457,-650,-108,329,11,306,-92,
-249,-431,-1036,-1299,-947,-706,-455,-40,-237,-104,25,-485,-313,-391,-404,-406,
-853,-1002,-968,-1105,-1075,-766,-899,-980,-231,486,1010,1412,1245,856,776,645,
782,500,340,1038,941,1102,1259,1073,1090,902,765,1098,1272,886,1203,1792,
999,1200,1361,1145,1370,1741,2046,2266,2050,1497,1193,1602,1368,1117,1486,1740,
1828,1860,2274,2068,2215,2368,2288,2522,2093,2214,2292,1903,1658,1749,1353,1117,
1150,1126,1075,1759,2181,2400,2521,2153,2147,1889,1757,1852,2083,1915,2011,2404,
1979,2080,2126,1767,1709,1962,1870,2165,2158,1954,1833,1941,1859,1723,2058,2113,
2393,2305,2455,2104,1750,1607,1349,1208,1212,1057,1313,1417,1229,1652,1142,1094,
702,370,386,478,755,787,433,265,119,-278,-358,-523,-741,-828,-1002,-1140,
-1182,-1053,-1104,-1295,-1572,-1594,-1490,-1318,-1467,-1668,-2062,-2569,-2800,-2808,-2676,-2230,
-1558,-1221,-1080,-718,-875,-1062,-833,-990,-1221,-1009,-1052,-1048,-692,-629,-535,-68,
68,163,267,285,568,407,118,187,-287,-599,-492,-520,-200,62,454,1097,
1399,1397,1157,1028,886,911,818,1008,979,919,1036,841,749,534,502,801,
790,1156,1313,1319,1194,629,562,244,257,386,496,707,769,870,490,186,
-95,-232,-61,-62,252,432,409,592,354,235,176,43,172,349,828,876,
776,658,523,334,154,21,83,196,408,516,324,255,-106,-234,-451,-612,
-683,-466,-445,-396,-362,-555,-610,-476,-408,-377,-285,-368,58,52,-64,-284,
-608,-667,-640,-404,-362,-263,-198,-194,-58,-279,-408,-488,-545,-410,-406,-500,
-581,-489,-562,-593,-505,-485,-423,-292,-141,-157,-287,-401,-412,-405,-305,-219,
-241,-165,-124,-83,-67,-9,-246,-171,-104,-4,23,60,232,327,326,206,
234,163,265,352,366,240,209,206,150,243,287,365,407,421,451,471,
455,496,371,306,272,180,222,253,300,260,211,111,110,81,51,122,
72,66,133,65,75,5,34,81,93,160,135,125,178,154,86,3,
-29,-55,-8,45,47,1,-14,3,0,-27,8,-23,-14,-33,-21,-41,
-92,-86,-72,-63,-31,-39,-33,-7,10,-9,-15,-37,-10,6,-12,-16,
-26,-27,-10,-22,-13,-2,-11,-11,-16,-14,-17,-12,-14,-14,-10,-12,
-11,-5,0
};

static void gen_sounds(void) {
    static const float LEN[SN_COUNT] = {0.18f, 0.17f, 0.18f, 0.20f, 0.32f, 0.14f, 0.11f, 0.24f, 0.12f, 0.10f, 0.16f, 0.28f,
        1.30f, 0.90f, 0.07f, 0.60f, 0.30f, 0.70f, 0.20f, 0.40f, 0.25f, 0.035f, 0.18f, 0.28f, 1.20f,
        0.34f, 0.30f, 2.90f, 1.45f, TANK_N / (float)SRATE, 2.40f, 1.00f, 0.90f};
    int off = 0;
    for (int id = 0; id < SN_COUNT; id++) {
        int n = (int)(LEN[id] * SRATE);
        if (off + n > SNDMEM) n = SNDMEM - off;
        float lp = 0, lp2 = 0, ph = 0, gate = 1;
        for (int i = 0; i < n; i++) {
            float t = (float)i / SRATE, p = (float)i / n, w = snoise(), s = 0;
            switch (id) {
            case SN_STONE: lp += (w - lp) * 0.40f; s = lp * expf(-t * 24) * 1.3f + sinf(2 * PI * 95 * t) * expf(-t * 35) * 0.4f; break;
            case SN_WOOD:  lp += (w - lp) * 0.25f; ph += (190 - 80 * p) / SRATE; s = (sinf(2 * PI * ph) * 0.7f + lp * 0.7f) * expf(-t * 26); break;
            case SN_GRASS: lp += (w - lp) * 0.16f; s = lp * sinf(PI * p) * (0.6f + 0.4f * sinf(t * 190)) * 1.6f; break;
            case SN_SAND:  if ((i % 90) == 0) gate = 0.25f + fabsf(snoise()); lp += (w - lp) * 0.55f; s = (w - lp) * gate * (1 - p) * 0.7f; break;
            case SN_GLASS: s = (sinf(2 * PI * 2100 * t) + sinf(2 * PI * 3170 * t) * 0.7f + sinf(2 * PI * 4300 * t) * 0.5f) * expf(-t * 15) * 0.3f + w * expf(-t * 60) * 0.6f; break;
            case SN_CLOTH: lp += (w - lp) * 0.07f; s = lp * sinf(PI * p) * 2.2f; break;
            case SN_PLACE: lp += (w - lp) * 0.2f; s = sinf(2 * PI * 135 * t) * expf(-t * 38) * 0.8f + lp * expf(-t * 45); break;
            case SN_HURT:  ph += (340 - 190 * p) / SRATE; lp += ((ph - floorf(ph) < 0.5f ? 0.7f : -0.7f) - lp) * 0.3f; s = lp * (1 - p); break;
            case SN_HIT:   lp += (w - lp) * 0.3f; s = (lp + sinf(2 * PI * 110 * t) * 0.6f) * expf(-t * 30); break;
            case SN_PICK:  ph += (650 + 900 * p) / SRATE; s = sinf(2 * PI * ph) * sinf(PI * p) * 0.5f; break;
            case SN_EAT:   lp += (w - lp) * 0.35f; s = lp * (burst(t, 0, 45) + burst(t, 0.07f, 55) * 0.8f) * 1.2f; break;
            case SN_BURP:  ph += (115 + 25 * sinf(t * 55) - 40 * p) / SRATE; lp += (saw(ph) - lp) * 0.18f; s = lp * sinf(PI * p) * 1.2f; break;
            case SN_BOOM:  lp += (w - lp) * (0.20f - 0.17f * p); lp2 += (lp - lp2) * 0.4f; s = lp2 * expf(-t * 3.0f) * 2.6f + sinf(2 * PI * (62 - 30 * p) * t) * expf(-t * 4) * 0.7f; break;
            case SN_FUSE:  lp += (w - lp) * 0.5f; s = (w - lp) * (0.15f + 0.5f * p) * (p > 0.95f ? (1 - p) * 20 : 1); break;
            case SN_BEEP:  s = sinf(2 * PI * 1250 * t) * (1 - p) * 0.45f; break;
            case SN_BAA: { float vib = 0.65f + 0.35f * sinf(2 * PI * 17 * t); ph += (330 + 12 * sinf(2 * PI * 7 * t) - 45 * p) / SRATE;
                lp += (saw(ph) - lp) * 0.35f; lp2 += (lp - lp2) * 0.06f; s = (lp - lp2) * vib * sinf(PI * p) * 1.1f; break; }
            case SN_OINK:  ph += (165 + 60 * sinf(t * 40)) / SRATE; lp += (saw(ph) * 0.8f + w * 0.35f - lp) * 0.22f;
                s = lp * (p < 0.45f ? sinf(PI * p / 0.45f) : (p > 0.55f ? sinf(PI * (p - 0.55f) / 0.45f) : 0)) * 1.4f; break;
            case SN_GROAN: ph += (96 - 28 * p + 5 * sinf(t * 21)) / SRATE; lp += (saw(ph) + w * 0.15f - lp) * 0.09f; s = lp * sinf(PI * p) * 1.4f; break;
            case SN_SHEAR: lp += (w - lp) * 0.6f; { float e = burst(t, 0, 80) + burst(t, 0.09f, 70); s = ((w - lp) * 0.8f + sinf(2 * PI * 3400 * t) * 0.25f) * e; } break;
            case SN_SPLASH: lp += (w - lp) * (0.45f - 0.35f * p); s = lp * expf(-t * 8) * 1.2f; break;
            case SN_IGNITE: lp += (w - lp) * 0.5f; s = (w - lp) * (burst(t, 0, 90) + 0.35f * burst(t, 0.05f, 12)); break;
            case SN_CLICK: s = sinf(2 * PI * 900 * t) * (1 - p) * 0.35f; break;
            case SN_CRAFT: s = sinf(2 * PI * (p < 0.5f ? 520 : 780) * t) * sinf(PI * fmodf(p * 2, 1.0f)) * 0.45f; break;
            case SN_BREAKTOOL: s = w * expf(-t * 22) * 0.8f + sinf(2 * PI * (420 - 300 * p) * t) * (1 - p) * 0.4f; break;
            case SN_SLEEP: { int k = (int)(p * 3); if (k > 2) k = 2; static const float F[3] = {392, 330, 262};
                float q = p * 3 - k; s = sinf(2 * PI * F[k] * t) * sinf(PI * (q > 1 ? 1 : q)) * 0.35f; } break;
            case SN_DOOR:  ph += (170 + 130 * sinf(t * 31) * (1 - p) + 90 * p) / SRATE; lp += (saw(ph) - lp) * 0.16f;
                s = lp * sinf(PI * p) * 0.7f + burst(t, 0.24f, 45) * (w * 0.4f + sinf(2 * PI * 120 * t) * 0.5f); break;
            case SN_CHEST: ph += (260 + 90 * sinf(t * 55) + 140 * p) / SRATE; lp += (saw(ph) - lp) * 0.22f;
                s = lp * sinf(PI * p) * 0.6f + burst(t, 0, 60) * w * 0.35f; break;
            case SN_RUMBLE: lp += (w - lp) * 0.045f; lp2 += (lp - lp2) * 0.12f;
                s = (lp2 * 5.0f + sinf(2 * PI * 43 * t + sinf(t * 9) * 3) * 0.33f + lp * sinf(t * 23) * sinf(t * 7) * 1.3f)
                    * clampf(p * 6, 0, 1) * clampf((1 - p) * 4, 0, 1) + burst(t, 0, 7) * lp * 2.0f; break;
            case SN_PORTAL: ph += (70 + 260 * p * p) / SRATE;
                s = (sinf(2 * PI * ph) + sinf(2 * PI * ph * 1.503f) * 0.6f) * (0.55f + 0.45f * sinf(t * 38 * (1 + p))) * sinf(PI * p) * 0.5f; break;
            case SN_TANK: s = tank_ref[i < TANK_N ? i : TANK_N - 1] / 22000.0f; break; /* kullanici kaydi */
            case SN_ROAR: { /* boss kukremesi: derin, catlak, titresimli */
                float env = clampf(p * 10.0f, 0, 1) * powf(1.0f - p, 0.7f);
                ph += (62 + 38 * sinf(PI * p) - 14 * p + 7 * sinf(t * 31)) / SRATE;
                lp += (saw(ph) * 0.9f + w * 0.55f - lp) * 0.14f; lp2 += (lp - lp2) * 0.5f;
                s = (lp * 1.5f + lp2 * 0.6f) * env * (0.75f + 0.25f * sinf(t * 52)); } break;
            case SN_CHARGE: ph += (180 + 1500 * p * p) / SRATE; /* yukselen sarj sesi */
                s = (saw(ph) * 0.35f + sinf(2 * PI * ph) * 0.45f) * (0.25f + 0.75f * p) * (0.8f + 0.2f * sinf(t * 70)); break;
            case SN_LASER: ph += (820 + 140 * sinf(t * 47)) / SRATE; /* vizildayan isin */
                s = ((ph - floorf(ph) < 0.5f ? 0.3f : -0.3f) + w * 0.22f + sinf(2 * PI * ph * 0.5f) * 0.35f)
                    * clampf(p * 25, 0, 1) * clampf((1 - p) * 8, 0, 1); break;
            }
            s = clampf(s, -1.0f, 1.0f);
            if (i >= n - 32) s *= (n - i) / 32.0f; /* sonda tik sesi olmasin */
            sndmem[off + i] = (short)(s * 22000.0f);
        }
        snds[id].off = off; snds[id].len = n;
        off += n;
    }
}
static void init_audio(void) {
    for (int i = 0; i < 1024; i++) sintab[i] = sinf(2.0f * 3.14159265f * i / 1024.0f);
    gen_sounds();
    audioCh = sceAudioChReserve(PSP_AUDIO_NEXT_CHANNEL, ASAMP, PSP_AUDIO_FORMAT_STEREO);
    if (audioCh < 0) return;
    int t = sceKernelCreateThread("audio_mix", audio_thread, 0x12, 0x4000, THREAD_ATTR_USER, 0);
    if (t >= 0) sceKernelStartThread(t, 0, 0);
}
/* vol 0..1, pan -1 (sol) .. 1 (sag) */
static void snd_pan(int id, float vol, float pitch, float pan) {
    vol *= sndVol / 5.0f;
    if (vol < 0.02f) return;
    for (int k = 0; k < NVOICE; k++) {
        Voice *v = &voices[k];
        if (v->on) continue;
        v->d = sndmem + snds[id].off;
        v->pos = 0;
        v->end = (u32)snds[id].len << 16;
        v->step = (u32)(pitch * (SRATE / 44100.0f) * 65536.0f);
        v->vl = (int)(256 * vol * clampf(1.0f - pan, 0, 1));
        v->vr = (int)(256 * vol * clampf(1.0f + pan, 0, 1));
        __asm__ volatile("" ::: "memory");
        v->on = 1;
        return;
    }
}
static void snd(int id, float vol, float pitch) { snd_pan(id, vol, pitch, 0); }

/* ---------------- bloklar ---------------- */
enum { AIR, GRASS, DIRT, STONE, COBBLE, SAND, GRAVEL, LOG, LEAVES, PLANKS, WATER, BEDROCK,
       COAL, IRON, GOLD, DIAMOND, GLASS, BRICK, SNOW, TNT, GLOW, BOOKS, WORKBENCH, FURNACE, FIRE, PORK, COOKED, STICK,
       FLINT, INGOT_I, INGOT_G, POWDER, APPLE, FSTEEL, TOOL0, TOOL_LAST = TOOL0 + 15,
       /* yeni bloklar sona eklenir: eski kayitlardaki kimlikler degismez */
       TALLGRASS, ROSE, DANDY, CACTUS, SANDSTONE, SBRICK, WOOL, SHEARS,
       BED, BED_LAST = BED + 7, /* yatak: +0..3 ayak ucu (yon), +4..7 bas ucu; envanterde yalnizca BED */
       WFLOW, WFLOW_LAST = WFLOW + 6, WFALL, /* akan su: seviye 1..7 ve dusen su (WATER = kaynak) */
       FARM, FARM_WET, WHEAT, WHEAT_LAST = WHEAT + 3, CARROT, CARROT_LAST = CARROT + 3,
       CHEST, CHEST_LAST = CHEST + 3, /* +yon */
       DOOR, DOOR_LAST = DOOR + 15,   /* +yon (0..3), +4 acik, +8 ust yari */
       OBSID, CRYOBS, NETHER, MAGMA, GOLDB, ROCK, DARKROCK, MOSS, FRAME, SEAL, PORTAL, ALTAR,
       HOE, SEEDS, WHEATI, BREAD, CARROTI, BUCKET, WBUCKET,
       ZPORTAL, KEYCORE, EARTHCORE,
       STAIRW, STAIRC, /* merdiven: envanter esyalari (yon 0); ikon atlasina yalnizca bunlar sigar */
       STAIRV, STAIRV_LAST = STAIRV + 5, /* merdiven yon 1..3 (tahta: +0..2, tas: +3..5); yon = arka / yuksek taraf: 0 +x, 1 -x, 2 +z, 3 -z */
       FBOOK, /* SAC UZATMA KITABI: Kurucu Baba'yi uyandirir (esya) */
       LAVA, SPAWNER, /* LAV: akmayan, yakan sivi; SPAWNER: yeralti odalarindaki canavar kafesi */
       KHAIR, /* KURUCU BABA SACI: yerden toplanir */
       DCORE, /* COL CEKIRDEGI: col sunagini acar */
       REQORE, REQIEM, TMAP, TMAP_LAST = TMAP + 5, /* reqiem madeni, kulcesi, 6 define haritasi */
       BOW, ARROW, REQARROW, SPINNER, /* yay, ok, reqiem oku, doner bicak */
       DSTONE, BONESWORD, /* DINOZOR TAS AGI (Kum Dinozoru odulu), KEMIK KILICI (2 tas agi + 1 cubuk) */
       ICE, /* BUZ: dag bolgesi (donmus goller, buzul, buz magarasi) */
       YKEY, /* YETI ANAHTARI: yeti arenasinin karsisindaki zindan kapisini acar (esya) */
       NB }; /* ZPORTAL: Zigher portal blogu, KEYCORE: anahtar cekirdegi (esya), EARTHCORE: dunya cekirdegi (Kara Seytan odulu) */
#define TOOL(k,t) (TOOL0 + (k) * 4 + (t))
#define C1(r,g,b) {r,g,b,r,g,b,r,g,b}
static const struct { const char *n; u8 c[9]; float h; } BI[NB] = {
    {"HAVA", C1(0,0,0), 0},
    {"CIM", {98,160,60, 125,100,60, 121,85,55}, 0.6f},
    {"TOPRAK", C1(121,85,55), 0.5f},
    {"TAS", C1(125,125,125), 1.8f},
    {"KIRMA TAS", C1(100,100,100), 2.0f},
    {"KUM", C1(219,207,142), 0.5f},
    {"CAKIL", C1(136,126,126), 0.6f},
    {"ODUN", {160,130,80, 100,78,45, 160,130,80}, 1.5f},
    {"YAPRAK", C1(50,125,35), 0.2f},
    {"TAHTA", C1(170,135,80), 1.2f},
    {"SU", C1(50,90,220), 0},
    {"KAYA DIBI", C1(40,40,40), -1},
    {"KOMUR", C1(60,60,60), 2.5f},
    {"DEMIR CEVHERI", C1(205,165,135), 2.5f},
    {"ALTIN CEVHERI", C1(245,212,60), 2.8f},
    {"ELMAS", C1(80,230,220), 3.0f},
    {"CAM", C1(200,230,240), 0.3f},
    {"TUGLA", C1(150,70,55), 2.0f},
    {"KAR", C1(245,248,252), 0.3f},
    {"TNT", {200,60,50, 215,85,70, 200,60,50}, 0.0f},
    {"PARLAKTAS", C1(255,220,120), 0.5f},
    {"KITAPLIK", {170,135,80, 110,80,50, 170,135,80}, 1.2f},
    {"CALISMA MASASI", {170,135,80, 150,110,60, 170,135,80}, 1.5f},
    {"OCAK", C1(110,110,112), 2.5f},
    {"ATES", C1(255,150,30), 0},
    {"CIG ET", C1(235,140,140), 0},
    {"PISMIS ET", C1(150,85,45), 0},
    {"CUBUK", C1(126,92,48), 0},
    {"CAKMAK TASI", C1(80,82,90), 0},
    {"DEMIR KULCE", C1(200,200,208), 0},
    {"ALTIN KULCE", C1(240,200,60), 0},
    {"BARUT", C1(110,110,114), 0},
    {"ELMA", C1(205,35,35), 0},
    {"CAKMAK", C1(150,152,160), 0},
    {"TAHTA KAZMA", C1(160,122,66), 0},
    {"TAS KAZMA", C1(130,130,130), 0},
    {"DEMIR KAZMA", C1(224,224,228), 0},
    {"ELMAS KAZMA", C1(90,230,222), 0},
    {"TAHTA BALTA", C1(160,122,66), 0},
    {"TAS BALTA", C1(130,130,130), 0},
    {"DEMIR BALTA", C1(224,224,228), 0},
    {"ELMAS BALTA", C1(90,230,222), 0},
    {"TAHTA KUREK", C1(160,122,66), 0},
    {"TAS KUREK", C1(130,130,130), 0},
    {"DEMIR KUREK", C1(224,224,228), 0},
    {"ELMAS KUREK", C1(90,230,222), 0},
    {"TAHTA KILIC", C1(160,122,66), 0},
    {"TAS KILIC", C1(130,130,130), 0},
    {"DEMIR KILIC", C1(224,224,228), 0},
    {"ELMAS KILIC", C1(90,230,222), 0},
    {"UZUN CIM", C1(92,150,52), 0},
    {"KIRMIZI CICEK", C1(205,40,40), 0},
    {"SARI CICEK", C1(240,215,40), 0},
    {"KAKTUS", C1(50,130,50), 0.5f},
    {"KUM TASI", C1(214,200,140), 1.4f},
    {"TAS TUGLA", C1(125,125,125), 2.0f},
    {"YUN", C1(232,232,226), 0.7f},
    {"MAKAS", C1(200,200,208), 0},
    {"YATAK", C1(180,40,40), 0.3f},
    {"YATAK", C1(180,40,40), 0.3f},
    {"YATAK", C1(180,40,40), 0.3f},
    {"YATAK", C1(180,40,40), 0.3f},
    {"YATAK", C1(180,40,40), 0.3f},
    {"YATAK", C1(180,40,40), 0.3f},
    {"YATAK", C1(180,40,40), 0.3f},
    {"YATAK", C1(180,40,40), 0.3f},
    [WFLOW ... WFALL] = {"SU", C1(50,90,220), 0},
    [FARM] = {"TARLA", C1(110,76,50), 0.5f}, [FARM_WET] = {"TARLA", C1(80,54,36), 0.5f},
    [WHEAT ... WHEAT_LAST] = {"BUGDAY EKINI", C1(170,180,60), 0},
    [CARROT ... CARROT_LAST] = {"HAVUC EKINI", C1(80,160,50), 0},
    [CHEST ... CHEST_LAST] = {"SANDIK", C1(160,115,55), 1.5f},
    [DOOR ... DOOR_LAST] = {"KAPI", C1(160,122,70), 1.2f},
    [OBSID] = {"OBSIDYEN", C1(34,22,52), 5.0f}, [CRYOBS] = {"AGLAYAN OBSIDYEN", C1(70,30,120), 9.0f},
    [NETHER] = {"NETHERRACK", C1(115,45,45), 0.6f}, [MAGMA] = {"MAGMA", C1(180,80,25), 0.9f},
    [GOLDB] = {"ALTIN BLOGU", C1(245,205,60), 2.8f}, [ROCK] = {"KAYA", C1(122,124,128), 2.0f},
    [DARKROCK] = {"KARA KAYA", C1(60,62,68), 2.5f}, [MOSS] = {"YOSUNLU TOPRAK", C1(80,130,55), 0.6f},
    [FRAME] = {"MUHUR TASI", C1(84,86,92), -1}, [SEAL] = {"MUHURLU KAPI", C1(60,60,66), -1},
    [PORTAL] = {"KARA PORTAL", C1(8,0,14), -1}, [ALTAR] = {"SUNAK TASI", C1(120,122,126), -1},
    [HOE] = {"CAPA", C1(150,152,160), 0}, [SEEDS] = {"TOHUM", C1(120,170,60), 0},
    [WHEATI] = {"BUGDAY", C1(220,185,70), 0}, [BREAD] = {"EKMEK", C1(190,130,55), 0},
    [CARROTI] = {"HAVUC", C1(240,130,30), 0}, [BUCKET] = {"KOVA", C1(190,192,200), 0},
    [WBUCKET] = {"SU KOVASI", C1(70,120,230), 0},
    [ZPORTAL] = {"ZIGHER PORTALI", C1(150,60,230), -1}, [KEYCORE] = {"ANAHTAR CEKIRDEGI", C1(110,230,230), 0},
    [EARTHCORE] = {"DUNYA CEKIRDEGI", C1(255,150,40), 0}, [KHAIR] = {"KURUCU SACI", C1(236,236,240), 0}, [DCORE] = {"COL CEKIRDEGI", C1(120,230,60), 0}, [BOW] = {"YAY", C1(150,100,55), 0}, [ARROW] = {"OK", C1(200,200,200), 0}, [REQARROW] = {"REQIEM OKU", C1(220,70,255), 0}, [SPINNER] = {"DONER BICAK", C1(190,200,215), 0}, [DSTONE] = {"DINOZOR TAS AGI", C1(176,174,166), 0}, [BONESWORD] = {"KEMIK KILICI", C1(236,230,210), 0}, [ICE] = {"BUZ", C1(170,210,240), 0.5f},
    [REQORE] = {"REQIEM MADENI", C1(170,40,200), 6.0f}, [REQIEM] = {"REQIEM", C1(220,70,255), 0},
    [TMAP + 0] = {"DEFINE HARITASI 1", C1(210,180,120), 0}, [TMAP + 1] = {"DEFINE HARITASI 2", C1(210,180,120), 0}, [TMAP + 2] = {"DEFINE HARITASI 3", C1(210,180,120), 0}, [TMAP + 3] = {"DEFINE HARITASI 4", C1(210,180,120), 0}, [TMAP + 4] = {"DEFINE HARITASI 5", C1(210,180,120), 0}, [TMAP + 5] = {"DEFINE HARITASI 6", C1(210,180,120), 0},
    [FBOOK] = {"SAC UZATMA KITABI", C1(130,70,170), 0}, [YKEY] = {"YETI ANAHTARI", C1(236,196,62), 0},
    [STAIRW] = {"TAHTA MERDIVEN", C1(170,135,80), 1.2f},
    [STAIRC] = {"TAS MERDIVEN", C1(110,110,110), 2.0f},
    [STAIRV ... STAIRV_LAST] = {"MERDIVEN", C1(140,125,95), 1.5f},
    [LAVA] = {"LAV", C1(255,110,20), -1}, [SPAWNER] = {"CANAVAR KAFESI", C1(60,70,95), 5.0f}
};

#define NW (WX * WY * WZ)
static u8 worlds[5][NW];   /* 3 = col dunyasi (boyut 4), 4 = dag bolgesi (yeryuzunun kuzeye devami) */
typedef struct { int on, req, charged, breaks, boss, hand, bone; float x, y, z, vx, vy, vz, life, dmg, delay; } Arrow; /* bone: kemik kilicinin kemigi */
#define MAXARROW 12
static Arrow arrows[MAXARROW];
static float bowT, boneT, spinA, spinCd; static int spinning;
#define BONE_CHARGE 0.4f /* kemik kilicinin sarji cok kisa */
static void ranged_update(float dt);
static void devil_powers(u32 pr);
static void devil_powers_update(float dt);
static void draw_devil_powers(void);
static void draw_arrows(void);
static void bow_shoot(int req, float t);
static void bone_shoot(void);
static void map_hud(void);
static int vl_n = -1, vl_x[24], vl_z[24]; /* aydinlik dunyadaki evler */
static int dz_scanned, dz_on, dz_x, dz_y, dz_z, dz_latch; static float dz_t, dz_pt; /* col sunagi */
//   /* 0 = yeryuzu, 1 = karanlik dunya, 2 = Zigher; boyut 3 (VOID) worlds[1] bellegini kullanir */
static u8 *world = worlds[0];
static int ylide, ext_bad; /* ylide: coken salondan suzulerek inis (dusme hasari yok); ext_bad: kayitta dag bolgesi gecersiz */
static int cur_dim, mtn; /* mtn = 1: dag bolgesindeyiz (boyut degil; cur_dim 0 kalir, harita dizisi worlds[4]) */
#define CDIM ((cur_dim == 0 && mtn) ? 5 : cur_dim) /* sandik kaydi icin boyut numarasi */
static int reborn;         /* DUNYA CEKIRDEGI karanlik dunya portalina atildi: karanlik dunya yok oldu, yerine AYDINLIK DUNYA geldi (cur_dim 1) */
#define LIGHTW (cur_dim == 1 && reborn)      /* aydinlik dunyadayiz */
#define DARKDIM (cur_dim && cur_dim != 4 && !LIGHTW)         /* karanlik boyutlardan biri (karanlik dunya, Zigher, VOID) */
static signed char topy[WX * WZ];
static u8 hmap[WX * WZ];

static int inb(int x, int y, int z) { return x >= 0 && x < WX && y >= 0 && y < WY && z >= 0 && z < WZ; }
static u8 gb(int x, int y, int z) {
    if (y >= WY) return AIR;
    if (!inb(x, y, z)) return BEDROCK;
    return world[IDX(x, y, z)];
}
static int is_item(u8 b) { return (b >= PORK && b <= TOOL_LAST) || b == SHEARS || (b >= HOE && b <= WBUCKET) || b == KEYCORE || b == EARTHCORE || b == FBOOK || b == KHAIR || b == DCORE || b == YKEY || (b >= REQIEM && b <= BONESWORD); }
/* blok mu (dunyaya konabilir) yoksa esya mi */
static int is_block(u8 b) { return b != AIR && b < NB && !is_item(b); }
static int is_bed(u8 b) { return b >= BED && b <= BED_LAST; }
static int is_water(u8 b) { return b == WATER || (b >= WFLOW && b <= WFALL); }
static int is_crop(u8 b) { return b >= WHEAT && b <= CARROT_LAST; }
static int is_farm(u8 b) { return b == FARM || b == FARM_WET; }
static int is_chest(u8 b) { return b >= CHEST && b <= CHEST_LAST; }
static int is_door(u8 b) { return b >= DOOR && b <= DOOR_LAST; }
static int is_stair(u8 b) { return b == STAIRW || b == STAIRC || (b >= STAIRV && b <= STAIRV_LAST); }
static int stair_mat(u8 b) { return b == STAIRW ? 0 : (b == STAIRC ? 1 : (b - STAIRV) / 3); } /* 0 tahta, 1 tas */
static int stair_dir(u8 b) { return (b == STAIRW || b == STAIRC) ? 0 : (b - STAIRV) % 3 + 1; }
static u8 stair_id(int mat, int d) { return d == 0 ? (u8)(mat ? STAIRC : STAIRW) : (u8)(STAIRV + mat * 3 + d - 1); }
static int falls(u8 b) { return b == SAND || b == GRAVEL; }
#define BED_H 0.5625f
static const int BDX[4] = {1, -1, 0, 0}, BDZ[4] = {0, 0, 1, -1}; /* ayak ucundan bas ucuna */
static int is_plant(u8 b) { return b == TALLGRASS || b == ROSE || b == DANDY || is_crop(b); }
static int plant_ground(u8 b) { return b == GRASS || b == DIRT || b == SAND || b == MOSS; }
static int can_stay(u8 plant, u8 ground) { return is_crop(plant) ? is_farm(ground) : plant_ground(ground); }
/* tam kup olmayan, ayri mesh'lenen bloklar */
static int is_custom(u8 b) { return is_plant(b) || is_bed(b) || is_chest(b) || is_door(b) || is_stair(b) || b == ALTAR; }
/* mesh'i olmayan bloklar: muhur ve portal ozel olarak cizilir */
static int is_hidden(u8 b) { return b == SEAL || b == PORTAL; }
static int solid_b(u8 b) { return b != AIR && !is_water(b) && b != LAVA && b != FIRE && !is_plant(b) && b != PORTAL && b != ZPORTAL; }
static int unbreakable(u8 b) { return b == LAVA || b == BEDROCK || b == FRAME || b == SEAL || b == PORTAL || b == ALTAR || b == ZPORTAL; }
static int blocks_light(u8 b) { return b != AIR && !is_water(b) && b != GLASS && b != FIRE && !is_custom(b) && !is_hidden(b) && b != ZPORTAL; }
/* arkasini tamamen kapatan blok (gorunurluk hesabi icin) */
static int opaque_b(u8 b) { return blocks_light(b) && b != LEAVES; }
/* blogun dolu kismi (hucre icinde 0..1): carpisma, secim ve kamera bunu kullanir */
static void block_box(u8 b, float *q) { /* q: x0 y0 z0 x1 y1 z1 */
    q[0] = q[1] = q[2] = 0; q[3] = q[4] = q[5] = 1;
    if (is_bed(b)) q[4] = BED_H;
    else if (is_stair(b)) { /* arka (yuksek) yari: tam yukseklik */
        int d = stair_dir(b);
        if (d == 0) q[0] = 0.5f; else if (d == 1) q[3] = 0.5f; else if (d == 2) q[2] = 0.5f; else q[5] = 0.5f;
    }
    else if (is_chest(b)) { q[0] = q[2] = 1.0f / 16; q[3] = q[5] = 15.0f / 16; q[4] = 14.0f / 16; }
    else if (b == ALTAR) { q[0] = q[2] = 3.0f / 16; q[3] = q[5] = 13.0f / 16; q[4] = 9.0f / 16; }
    else if (is_door(b)) {
        int d = (b - DOOR) & 3, open = (b - DOOR) & 4;
        static const int CL[4] = {0, 1, 2, 3}, OP[4] = {2, 3, 1, 0}; /* 0: x-, 1: x+, 2: z-, 3: z+ */
        int side = open ? OP[d] : CL[d];
        if (side == 0) q[3] = 3.0f / 16;
        else if (side == 1) q[0] = 13.0f / 16;
        else if (side == 2) q[5] = 3.0f / 16;
        else q[2] = 13.0f / 16;
    }
}

/* merdivenin on (alcak) yari: yarim yukseklikte ikinci kutu; merdiven degilse 0 */
static int block_box2(u8 b, float *q) {
    if (!is_stair(b)) return 0;
    int d = stair_dir(b);
    q[0] = q[1] = q[2] = 0; q[3] = q[5] = 1; q[4] = 0.5f;
    if (d == 0) q[3] = 0.5f; else if (d == 1) q[0] = 0.5f; else if (d == 2) q[5] = 0.5f; else q[2] = 0.5f;
    return 1;
}
/* secim cizgisi / catlak: merdivenin tum hucresi */
static void sel_box(u8 b, float *q) {
    if (is_stair(b)) { q[0] = q[1] = q[2] = 0; q[3] = q[4] = q[5] = 1; }
    else block_box(b, q);
}

/* ---------------- dokular: kodla uretilen 16x16 piksel sanati (128x128 atlas) ---------------- */
#define ATW 128
#define ATH 512
static u32 __attribute__((aligned(16))) atlas[ATW * ATH];
enum { T_GRASS_T, T_GRASS_S, T_DIRT, T_STONE, T_COBBLE, T_SAND, T_GRAVEL, T_LOG_S, T_LOG_T, T_LEAVES,
       T_PLANKS, T_WATER, T_BEDROCK, T_COAL, T_IRON, T_GOLD, T_DIAM, T_GLASS, T_BRICK, T_SNOW,
       T_TNT_S, T_TNT_T, T_TNT_B, T_GLOW, T_BOOKS, T_PORK, T_COOKED, T_STICK, T_CRACK, T_BOW = T_CRACK + 8, T_ARROW,
       T_TOOL = 38, T_BENCH_T = 54, T_BENCH_S, T_FURN_T, T_FURN_S, T_FIRE, T_FLINT, T_INGOT_I, T_INGOT_G,
       T_POWDER, T_APPLE, T_FSTEEL,
       T_TALLGRASS, T_ROSE, T_DANDY, T_CACT_S, T_CACT_T, T_SANDST_S, T_SANDST_T, T_SBRICK,
       T_WOOL, T_SHEARS, T_BED_TF, T_BED_TH, T_BED_SF, T_BED_SH, T_BED_ICON,
       T_FARM_D, T_FARM_W, T_WHEAT, T_CARROT = T_WHEAT + 4, T_CHEST_T = T_CARROT + 4, T_CHEST_S, T_CHEST_F,
       T_DOOR_LO, T_DOOR_HI, T_DOOR_ICON, T_OBSID, T_CRYOBS, T_NETHER, T_MAGMA, T_GOLDB, T_ROCK, T_DARKROCK,
       T_MOSS, T_FRAME, T_ALTAR, T_HOE, T_SEEDS, T_WHEATI, T_BREAD, T_CARROTI, T_BUCKET, T_WBUCKET, T_ZPORTAL, T_KEYCORE, T_EARTHCORE, T_STAIRW_ICON, T_STAIRC_ICON, T_FBOOK, T_LAVA, T_SPAWNER, T_KHAIR, T_DCORE, T_REQORE, T_REQIEM, T_TMAP, T_REQARROW, T_SPIN, T_DSTONE, T_BSWORD, T_ICE, T_YKEY, T_END };
_Static_assert(T_END <= 256, "doku atlasi 256 karo alir");

/* blok -> {ust, yan, alt} doku */
static const u8 TILE[NB][3] = {
    {0,0,0},
    {T_GRASS_T, T_GRASS_S, T_DIRT}, {T_DIRT,T_DIRT,T_DIRT}, {T_STONE,T_STONE,T_STONE}, {T_COBBLE,T_COBBLE,T_COBBLE},
    {T_SAND,T_SAND,T_SAND}, {T_GRAVEL,T_GRAVEL,T_GRAVEL}, {T_LOG_T, T_LOG_S, T_LOG_T}, {T_LEAVES,T_LEAVES,T_LEAVES},
    {T_PLANKS,T_PLANKS,T_PLANKS}, {T_WATER,T_WATER,T_WATER}, {T_BEDROCK,T_BEDROCK,T_BEDROCK},
    {T_COAL,T_COAL,T_COAL}, {T_IRON,T_IRON,T_IRON}, {T_GOLD,T_GOLD,T_GOLD}, {T_DIAM,T_DIAM,T_DIAM},
    {T_GLASS,T_GLASS,T_GLASS}, {T_BRICK,T_BRICK,T_BRICK}, {T_SNOW,T_SNOW,T_SNOW},
    {T_TNT_T, T_TNT_S, T_TNT_B}, {T_GLOW,T_GLOW,T_GLOW}, {T_PLANKS, T_BOOKS, T_PLANKS},
    {T_BENCH_T, T_BENCH_S, T_PLANKS}, {T_FURN_T, T_FURN_S, T_FURN_T}, {T_FIRE, T_FIRE, T_FIRE},
    [TALLGRASS] = {T_TALLGRASS, T_TALLGRASS, T_TALLGRASS}, [ROSE] = {T_ROSE, T_ROSE, T_ROSE},
    [DANDY] = {T_DANDY, T_DANDY, T_DANDY}, [CACTUS] = {T_CACT_T, T_CACT_S, T_CACT_T},
    [SANDSTONE] = {T_SANDST_T, T_SANDST_S, T_SANDST_T}, [SBRICK] = {T_SBRICK, T_SBRICK, T_SBRICK}, [WOOL] = {T_WOOL, T_WOOL, T_WOOL},
    [BED + 0] = {T_BED_TF, T_BED_SF, T_PLANKS},
    [BED + 1] = {T_BED_TF, T_BED_SF, T_PLANKS},
    [BED + 2] = {T_BED_TF, T_BED_SF, T_PLANKS},
    [BED + 3] = {T_BED_TF, T_BED_SF, T_PLANKS},
    [BED + 4] = {T_BED_TH, T_BED_SH, T_PLANKS},
    [BED + 5] = {T_BED_TH, T_BED_SH, T_PLANKS},
    [BED + 6] = {T_BED_TH, T_BED_SH, T_PLANKS},
    [BED + 7] = {T_BED_TH, T_BED_SH, T_PLANKS},
    [WFLOW ... WFALL] = {T_WATER, T_WATER, T_WATER},
    [FARM] = {T_FARM_D, T_DIRT, T_DIRT}, [FARM_WET] = {T_FARM_W, T_DIRT, T_DIRT},
    [WHEAT + 0] = {T_WHEAT+0, T_WHEAT+0, T_WHEAT+0}, [WHEAT + 1] = {T_WHEAT+1, T_WHEAT+1, T_WHEAT+1},
    [WHEAT + 2] = {T_WHEAT+2, T_WHEAT+2, T_WHEAT+2}, [WHEAT + 3] = {T_WHEAT+3, T_WHEAT+3, T_WHEAT+3},
    [CARROT + 0] = {T_CARROT+0, T_CARROT+0, T_CARROT+0}, [CARROT + 1] = {T_CARROT+1, T_CARROT+1, T_CARROT+1},
    [CARROT + 2] = {T_CARROT+2, T_CARROT+2, T_CARROT+2}, [CARROT + 3] = {T_CARROT+3, T_CARROT+3, T_CARROT+3},
    [CHEST ... CHEST_LAST] = {T_CHEST_T, T_CHEST_S, T_CHEST_T},
    [DOOR ... DOOR + 7] = {T_DOOR_LO, T_DOOR_LO, T_DOOR_LO}, [DOOR + 8 ... DOOR_LAST] = {T_DOOR_HI, T_DOOR_HI, T_DOOR_HI},
    [OBSID] = {T_OBSID, T_OBSID, T_OBSID}, [CRYOBS] = {T_CRYOBS, T_CRYOBS, T_CRYOBS},
    [NETHER] = {T_NETHER, T_NETHER, T_NETHER}, [MAGMA] = {T_MAGMA, T_MAGMA, T_MAGMA},
    [GOLDB] = {T_GOLDB, T_GOLDB, T_GOLDB}, [ROCK] = {T_ROCK, T_ROCK, T_ROCK},
    [DARKROCK] = {T_DARKROCK, T_DARKROCK, T_DARKROCK}, [MOSS] = {T_MOSS, T_DIRT, T_DIRT},
    [FRAME] = {T_FRAME, T_FRAME, T_FRAME}, [SEAL] = {T_FRAME, T_FRAME, T_FRAME},
    [PORTAL] = {T_OBSID, T_OBSID, T_OBSID}, [ALTAR] = {T_ALTAR, T_ROCK, T_ROCK},
    [ZPORTAL] = {T_ZPORTAL, T_ZPORTAL, T_ZPORTAL}, [ICE] = {T_ICE, T_ICE, T_ICE},
    [REQORE] = {T_REQORE, T_REQORE, T_REQORE}, [LAVA] = {T_LAVA, T_LAVA, T_LAVA}, [SPAWNER] = {T_SPAWNER, T_SPAWNER, T_SPAWNER},
    [STAIRW] = {T_PLANKS, T_PLANKS, T_PLANKS}, [STAIRC] = {T_COBBLE, T_COBBLE, T_COBBLE},
    [STAIRV + 0] = {T_PLANKS, T_PLANKS, T_PLANKS}, [STAIRV + 1] = {T_PLANKS, T_PLANKS, T_PLANKS}, [STAIRV + 2] = {T_PLANKS, T_PLANKS, T_PLANKS},
    [STAIRV + 3] = {T_COBBLE, T_COBBLE, T_COBBLE}, [STAIRV + 4] = {T_COBBLE, T_COBBLE, T_COBBLE}, [STAIRV + 5] = {T_COBBLE, T_COBBLE, T_COBBLE},
};
static int item_tile(u8 id) {
    switch (id) {
    case PORK: return T_PORK;      case COOKED: return T_COOKED;  case STICK: return T_STICK;
    case FLINT: return T_FLINT;    case INGOT_I: return T_INGOT_I; case INGOT_G: return T_INGOT_G;
    case POWDER: return T_POWDER;  case APPLE: return T_APPLE;    case FSTEEL: return T_FSTEEL;
    case SHEARS: return T_SHEARS;
    case HOE: return T_HOE;        case SEEDS: return T_SEEDS;   case WHEATI: return T_WHEATI;
    case BREAD: return T_BREAD;    case CARROTI: return T_CARROTI;
    case BUCKET: return T_BUCKET;  case WBUCKET: return T_WBUCKET;
    case KEYCORE: return T_KEYCORE;
    case EARTHCORE: return T_EARTHCORE;
    case FBOOK: return T_FBOOK;
    case KHAIR: return T_KHAIR;
    case DCORE: return T_DCORE;
    case YKEY: return T_YKEY;
    case REQIEM: return T_REQIEM;
    case BOW: return T_BOW;
    case ARROW: return T_ARROW;
    case REQARROW: return T_REQARROW;
    case SPINNER: return T_SPIN;
    case DSTONE: return T_DSTONE;
    case BONESWORD: return T_BSWORD;
    case TMAP ... TMAP_LAST: return T_TMAP;
    }
    return T_TOOL + (id - TOOL0);
}
static void tile_uv(int t, float u, float v, float *U, float *V) {
    *U = ((t & 7) * 16 + 0.04f + u * 15.92f) * (1.0f / ATW);
    *V = ((t >> 3) * 16 + 0.04f + v * 15.92f) * (1.0f / ATH);
}
static void face_uvp(int f, const int *p, int tile, float *U, float *V) {
    float u, v;
    switch (f) {
    case 0: u = 1 - p[2]; v = 1 - p[1]; break;
    case 1: u = p[2];     v = 1 - p[1]; break;
    case 2: case 3: u = p[0]; v = p[2]; break;
    case 4: u = p[0];     v = 1 - p[1]; break;
    default: u = 1 - p[0]; v = 1 - p[1]; break;
    }
    tile_uv(tile, u, v, U, V);
}

static float tz(int t, int x, int y) {
    u32 h = (u32)(t * 7919 + 13) * 374761393u + (u32)(x + 100) * 668265263u + (u32)(y + 100) * 2147483629u;
    h = (h ^ (h >> 13)) * 1274126177u; h ^= h >> 16;
    return (h & 0xFFFF) / 65535.0f;
}
static float tvn(int t, float x, float y) {
    x *= 0.25f; y *= 0.25f;
    int ix = (int)floorf(x), iy = (int)floorf(y);
    float fx = sm(x - ix), fy = sm(y - iy);
    return lerp(lerp(tz(t, ix, iy), tz(t, ix + 1, iy), fx), lerp(tz(t, ix, iy + 1), tz(t, ix + 1, iy + 1), fx), fy);
}
static u32 col3(int r, int g, int b, float m, int a) {
    int R = (int)(r * m), G = (int)(g * m), B = (int)(b * m);
    R = R < 0 ? 0 : (R > 255 ? 255 : R);
    G = G < 0 ? 0 : (G > 255 ? 255 : G);
    B = B < 0 ? 0 : (B > 255 ? 255 : B);
    return RGBA(R, G, B, a);
}
static u32 stone_px(int t, int x, int y) {
    float m = 0.74f + tz(t, x, y) * 0.2f + tvn(t + 50, x, y) * 0.3f;
    return col3(128, 128, 128, m, 255);
}
/* kilic dokusu (16x16): pomel, sarmal kabza, kruvazor (ortada mucevher), sivrilen ve kenarlari isiklandirilmis bicak.
 * t: kabzadan uca (capraz eksen boyunca), w: capraz eksene dik. Isik sol ustten gelir. */
static const u8 SW_BL[5][4][3] = { /* parlak, acik, orta, koyu */
    {{222,178,106},{190,146, 82},{154,112, 58},{108, 76, 40}},   /* tahta */
    {{206,206,208},{164,164,168},{126,126,132},{ 84, 84, 92}},   /* tas */
    {{255,255,255},{230,233,240},{194,199,212},{140,146,164}},   /* demir */
    {{220,255,252},{112,242,232},{ 58,200,200},{ 28,140,154}},   /* elmas */
    {{255,252,240},{238,232,212},{206,198,174},{150,140,116}}};  /* kemik */
static const u8 SW_GB[4][3] = {{196,150,84},{160,118,62},{122,86,44},{86,58,30}}; /* kabza / kruvazor rengi */
static u32 sword_px(int tier, int x, int y) {
    float px = x + 0.5f, py = y + 0.5f;
    float t = (px - py + 15.0f) * 0.7071f, w = (px + py - 16.0f) * 0.7071f, aw = fabsf(w);
    float n = 0.965f + tz(60 + tier, x, y) * 0.07f;
    const u8 *c;
    if (t >= 6.4f && t <= 21.3f) { /* bicak: tabanda genis, uca dogru sivrilir */
        float hw = 1.46f - (t - 6.4f) * 0.07f;
        if (aw > hw) return 0;
        int s;
        if (t > 19.4f) s = 0;
        else if (w < -1.0f) s = 1;
        else if (w < -0.35f) s = 0;
        else if (w <= 0.35f) s = 1;
        else if (w <= 1.0f) s = 2;
        else s = 3;
        if (t < 7.8f && s < 3) s++; /* kruvazorun golgesi */
        c = SW_BL[tier][s];
        return col3(c[0], c[1], c[2], n, 255);
    }
    if (t >= 5.2f && t < 6.4f) { /* kruvazor */
        if (aw > 2.2f) return 0;
        if (aw < 0.4f) { c = SW_BL[tier][1]; return col3(c[0], c[1], c[2], n, 255); } /* ortadaki mucevher */
        c = SW_GB[aw > 1.6f ? 3 : (t >= 5.9f ? 1 : 2)];
        return col3(c[0], c[1], c[2], n, 255);
    }
    if (t >= 1.4f && t < 5.2f) { /* kabza: sarmal bantli */
        if (aw > 0.5f) return 0;
        c = SW_GB[((int)(t / 1.4f) & 1) ? 1 : 2];
        return col3(c[0], c[1], c[2], n, 255);
    }
    if (t < 1.4f && aw <= 1.0f) { /* pomel */
        c = SW_GB[w < -0.3f ? 1 : (w > 0.3f ? 3 : 2)];
        return col3(c[0], c[1], c[2], n, 255);
    }
    return 0;
}
static u32 tool_px(int kind, int tier, int x, int y) {
    if (kind == 3) return sword_px(tier, x, y);
    static const u8 TC[4][3] = {{160,122,66}, {130,130,130}, {224,224,228}, {90,230,222}};
    float px = x + 0.5f, py = y + 0.5f;
    float u = (px - py + 12) * 0.7071f, w = (px + py - 16) * 0.7071f, aw = fabsf(w);
    int head = 0, hand = 0;
    switch (kind) {
    case 0: {
        float dx = px - 6, dy = py - 10, r = sqrtf(dx * dx + dy * dy), uu = (dx - dy) * 0.7071f;
        head = r >= 5.0f && r <= 7.3f && uu >= 0.45f * r;
        hand = aw < 0.75f && u >= 0.5f && u <= 12.5f; break; }
    case 1:
        head = u >= 7.4f && u <= 12.4f && w >= -0.9f && w <= 1.8f + 3.2f * sinf(PI * (u - 7.4f) / 5.0f);
        hand = aw < 0.75f && u >= 0.5f && u <= 12.8f; break;
    case 2: {
        float a = (u - 12.0f) / 3.4f, b = w / 2.3f;
        head = a * a + b * b <= 1.0f;
        hand = aw < 0.75f && u >= 0.5f && u <= 10.0f; break; }
    default:
        hand = aw < 0.75f && u >= 1.5f && u <= 13.5f; break;
    }
    float n = tz(40 + kind, x, y);
    if (head) return col3(TC[tier][0], TC[tier][1], TC[tier][2], 0.85f + n * 0.2f + (w > 0.5f ? 0.1f : (w < -0.5f ? -0.15f : 0)), 255);
    if (hand) return col3(126, 92, 48, 0.85f + n * 0.25f, 255);
    return 0;
}
static u32 cobble_px(int t, int x, int y) {
    float n = tz(t, x, y);
    int row = y / 5, off = (row & 1) * 2, cx = (x + off) / 5;
    if (y % 5 == 4 || (x + off) % 5 == 4) return col3(70, 70, 70, 0.9f + n * 0.2f, 255);
    return col3(125, 125, 125, 0.72f + tz(t, cx, row) * 0.45f + n * 0.12f, 255);
}
/* v4 karolari: tarim, sandik, kapi, harabe ve magara dokulari */
static u32 tile_px(int t, int x, int y);
static u32 shade_px_local(u32 c, float m) { int r = (int)((c & 255) * m), g = (int)(((c >> 8) & 255) * m), b = (int)(((c >> 16) & 255) * m); if (r > 255) r = 255; if (g > 255) g = 255; if (b > 255) b = 255; return RGBA(r, g, b, (c >> 24) & 255); }
static u32 tile_px2(int t, int x, int y) {
    if (t == T_STAIRW_ICON || t == T_STAIRC_ICON) { /* envanter ikonu: yandan gorunen iki basamak */
        int in = (y >= 8 && x >= 1 && x <= 14) || (y >= 1 && y < 8 && x >= 8 && x <= 14);
        if (!in) return 0;
        int edge = x == 1 || x == 14 || y == 15 || (y == 8 && x < 8) || y == 1 || (x == 8 && y < 8);
        u32 c = tile_px(t == T_STAIRC_ICON ? T_COBBLE : T_PLANKS, x, y);
        return shade_px_local(c, edge ? 0.62f : (y == 8 || y == 9 ? 1.1f : 1.0f));
    }
    float n = tz(t, x, y), bl = tvn(t + 30, x, y);
    if (t == T_FARM_D || t == T_FARM_W) {
        float m = (t == T_FARM_W ? 0.55f : 0.86f) + n * 0.2f;
        if (x % 4 == 0) m *= 0.66f; else if (x % 4 == 2) m *= 1.14f;
        return col3(121, 86, 58, m, 255);
    }
    if (t >= T_WHEAT && t < T_WHEAT + 4) {
        int s = t - T_WHEAT, top = 16 - (5 + s * 3);
        int c = x % 3, st = x / 3; /* bes sap */
        if (x >= 15) return 0;
        int h = top + (int)(tz(t, st, 7) * 3);
        if (y < h) return 0;
        int head = s >= 2 && y < h + 5;
        if (head) { if (c == 1 || ((y + st) & 1)) { return s == 3 ? col3(226, 190, 70, 0.8f + n * 0.35f, 255) : col3(150, 175, 60, 0.85f + n * 0.3f, 255); } return 0; }
        if (c != 1) return 0;
        return s == 3 ? col3(190, 165, 60, 0.8f + n * 0.3f, 255) : col3(70 + s * 25, 150 + s * 8, 45, 0.8f + n * 0.35f, 255);
    }
    if (t >= T_CARROT && t < T_CARROT + 4) {
        int s = t - T_CARROT, top = 16 - (5 + s * 3);
        if (s == 3 && y >= 12) { int st = (x + 1) / 5, cx = st * 5 + 1; int w = (15 - y) / 2 + 0; if (abs(x - cx - 1) <= w) return col3(240, 128, 28, 0.85f + n * 0.25f, 255); return 0; }
        int cl = x % 5, h = top + (int)(tz(t, x / 5, 9) * 3);
        if (y < h || x >= 15) return 0;
        int leaf = cl == 2 || (((y + x) & 1) == 0 && (cl == 1 || cl == 3)) || (y < h + 3 && ((x + y) % 3 == 0));
        return leaf ? col3(60, 150, 42, 0.75f + n * 0.45f, 255) : 0;
    }
    if (t == T_CHEST_T || t == T_CHEST_S || t == T_CHEST_F) {
        if (x == 0 || x == 15 || y == 0 || y == 15) return col3(62, 40, 18, 0.9f + n * 0.2f, 255);
        if (t != T_CHEST_T && y == 5) return col3(55, 35, 16, 1.0f, 255); /* kapak ayrimi */
        if (t == T_CHEST_F && x >= 6 && x <= 9 && y >= 3 && y <= 8) {
            if (x >= 7 && x <= 8 && y >= 6 && y <= 7) return col3(60, 60, 60, 1, 255);
            return col3(215, 215, 195, 0.8f + n * 0.25f, 255);
        }
        return col3(168, 118, 52, 0.82f + n * 0.14f + ((y / 4) & 1) * 0.1f, 255);
    }
    if (t == T_DOOR_LO || t == T_DOOR_HI) {
        if (x <= 1 || x >= 14 || (t == T_DOOR_HI && y <= 1) || (t == T_DOOR_LO && y >= 14)) return col3(104, 74, 38, 0.9f + n * 0.18f, 255);
        if (t == T_DOOR_HI && y >= 3 && y <= 10 && ((x >= 3 && x <= 6) || (x >= 9 && x <= 12))) {
            if (y == 6 || y == 7) return col3(104, 74, 38, 1.0f, 255);
            return 0; /* pencere */
        }
        if (t == T_DOOR_LO && x >= 11 && x <= 12 && y >= 2 && y <= 3) return col3(70, 70, 76, 1.0f, 255); /* tokmak */
        if (t == T_DOOR_LO && (y == 7 || x == 7 || x == 8)) return col3(126, 92, 48, 0.9f + n * 0.15f, 255);
        return col3(168, 128, 72, 0.85f + n * 0.14f + ((x / 3) & 1) * 0.08f, 255);
    }
    if (t == T_DOOR_ICON) {
        if (x < 4 || x > 11) return 0;
        if (x == 4 || x == 11 || y == 0 || y == 15 || y == 8) return col3(96, 68, 34, 1.0f, 255);
        if (y >= 2 && y <= 5 && (x == 6 || x == 7 || x == 9)) return col3(160, 200, 220, 1.0f, 255);
        if (x == 9 && y == 10) return col3(60, 60, 66, 1.0f, 255);
        return col3(172, 132, 76, 0.85f + n * 0.2f, 255);
    }
    if (t == T_OBSID || t == T_CRYOBS) {
        if (t == T_CRYOBS && tvn(t, x * 1.6f, y * 0.7f) > 0.63f) return col3(160, 60, 235, 0.8f + n * 0.4f, 255);
        float m = 0.6f + n * 0.4f + bl * 0.5f;
        if (n > 0.92f) return col3(100, 70, 150, 1.0f, 255);
        return col3(30, 20, 46, m, 255);
    }
    if (t == T_LAVA) { /* lav: parlak damarli, kor turuncu */
        float a = tvn(t, x * 0.9f, y * 0.9f), b2 = tvn(t + 7, x * 1.6f, y * 1.6f);
        if (b2 > 0.74f) return col3(255, 236, 120, 1.0f, 255);
        if (a > 0.58f) return col3(255, 160, 36, 0.95f + n * 0.1f, 255);
        if (a < 0.30f) return col3(150, 38, 10, 0.9f + n * 0.2f, 255);
        return col3(235, 88, 14, 0.9f + n * 0.15f, 255);
    }
    if (t == T_SPAWNER) { /* canavar kafesi: demir kafes, icinde mavi parilti */
        if (x < 2 || x > 13 || y < 2 || y > 13) return col3(58, 62, 76, 0.85f + n * 0.3f + ((x == 0 || y == 0) ? 0.15f : 0), 255);
        if (x == 5 || x == 10 || y == 5 || y == 10) return col3(98, 106, 128, 0.9f + n * 0.2f, 255);
        if (x >= 6 && x <= 9 && y >= 6 && y <= 9) return col3(120, 210, 255, 0.9f + n * 0.3f, 255);
        return col3(14, 16, 26, 0.8f + n * 0.3f, 255);
    }
    if (t == T_NETHER) { float m = 0.62f + n * 0.4f + bl * 0.45f; if (tvn(t + 9, x * 1.3f, y * 1.3f) < 0.35f) m *= 0.62f; return col3(118, 46, 46, m, 255); }
    if (t == T_MAGMA) {
        float a = fabsf(tvn(t, x * 1.2f, y * 1.2f) - 0.5f);
        if (a < 0.07f) return col3(255, 160 + (int)(n * 60), 40, 1.0f, 255);
        if (a < 0.13f) return col3(190, 70, 20, 0.9f + n * 0.2f, 255);
        return col3(82, 34, 24, 0.75f + n * 0.4f, 255);
    }
    if (t == T_GOLDB) {
        if (x == 0 || y == 0) return col3(255, 236, 140, 1.0f, 255);
        if (x == 15 || y == 15) return col3(180, 135, 30, 1.0f, 255);
        return col3(245, 202, 56, 0.9f + n * 0.12f + (((x + y) % 7) == 0 ? 0.12f : 0), 255);
    }
    if (t == T_ROCK) { float m = 0.72f + bl * 0.45f + n * 0.14f; if (fabsf(tvn(t + 5, x * 0.8f, y * 1.4f) - 0.5f) < 0.035f) m *= 0.68f; return col3(120, 124, 130, m, 255); }
    if (t == T_DARKROCK) { float m = 0.62f + bl * 0.5f + n * 0.18f; if (fabsf(tvn(t + 5, x * 1.2f, y * 0.9f) - 0.5f) < 0.05f) return col3(18, 18, 22, 1.0f, 255); return col3(64, 66, 74, m, 255); }
    if (t == T_MOSS) { float m = 0.65f + bl * 0.45f + n * 0.25f; return tvn(t + 3, x * 1.5f, y * 1.5f) > 0.6f ? col3(58, 98, 44, m, 255) : col3(88, 136, 56, m, 255); }
    if (t == T_FRAME) { /* iri koyu tas bloklar */
        int row = y / 8, jx = row ? 11 : 4;
        if (y % 8 == 7 || x == jx) return col3(46, 48, 54, 0.9f + n * 0.2f, 255);
        return col3(86, 90, 98, 0.8f + bl * 0.3f + n * 0.12f + ((y % 8) == 0 ? 0.14f : 0), 255);
    }
    if (t == T_ALTAR) { /* ustunde elmas oymasi olan tas */
        int d = abs(x * 2 - 15) + abs(y * 2 - 15);
        if (d >= 8 && d <= 11) return col3(90, 215, 225, 0.8f + n * 0.3f, 255);
        return col3(122, 124, 130, 0.76f + bl * 0.3f + n * 0.14f, 255);
    }
    if (t == T_HOE) {
        float u = (x - y + 12) * 0.7071f, w = (x + y + 1 - 16) * 0.7071f;
        if (u >= 10.2f && u <= 12.8f && w >= -4.6f && w <= 0.8f) return col3(200, 202, 212, 0.85f + n * 0.25f, 255);
        if (fabsf(w) < 0.75f && u >= 0.5f && u <= 11.5f) return col3(126, 92, 48, 0.85f + n * 0.25f, 255);
        return 0;
    }
    if (t == T_SEEDS) {
        static const u8 P[7][2] = {{4,5},{9,4},{12,8},{6,9},{3,12},{10,12},{8,7}};
        for (int i = 0; i < 7; i++) { int dx = x - P[i][0], dy = y - P[i][1]; if (dx >= 0 && dx <= 1 && dy >= 0 && dy <= 1) return col3(i & 1 ? 150 : 100, i & 1 ? 180 : 150, 50, dy ? 0.8f : 1.1f, 255); }
        return 0;
    }
    if (t == T_WHEATI) {
        float u = (x - y + 15) * 0.5f, w = x + y - 15;
        if (fabsf(w) <= 1 && u >= 0 && u <= 8) return col3(180, 145, 50, 0.9f + n * 0.2f, 255);
        if (u > 6 && u <= 14.5f && fabsf(w) <= 4.5f - fabsf(u - 10.5f) * 0.7f && ((x + y * 3) % 4 != 0)) return col3(232, 196, 74, 0.8f + n * 0.35f, 255);
        return 0;
    }
    if (t == T_BREAD) {
        float u = (x - y) * 0.7071f, w = (x + y - 15) * 0.7071f, e = u * u / 56.0f + w * w / 14.0f;
        if (e > 1) return 0;
        if (e > 0.72f) return col3(120, 76, 30, 0.9f + n * 0.2f, 255);
        if (fabsf(fmodf(u + 20.0f, 4.0f) - 2.0f) < 0.6f && w < 0.5f) return col3(236, 190, 110, 1.0f, 255);
        return col3(194, 134, 58, 0.85f + n * 0.25f, 255);
    }
    if (t == T_CARROTI) {
        float u = (x - y + 15) * 0.7071f, w = (x + y - 15) * 0.7071f;
        if (u >= 1 && u <= 14 && fabsf(w) <= (u - 1) * 0.24f) return col3(240, 128, 28, (((int)u % 3) == 0 ? 0.72f : 0.92f) + n * 0.15f, 255);
        if (x >= 11 && y <= 4 && ((x + y) % 2 == 0 || x == 12 || y == 2)) return col3(60, 160, 44, 0.85f + n * 0.3f, 255);
        return 0;
    }
    if (t == T_BUCKET || t == T_WBUCKET) {
        int inset = (y - 4) / 3;
        if (y >= 1 && y < 4 && ((x == 3 + (3 - y) || x == 12 - (3 - y)) || (y == 1 && x >= 5 && x <= 10))) return col3(150, 152, 160, 1.0f, 255);
        if (y < 4 || y > 14 || x < 2 + inset || x > 13 - inset) return 0;
        if (y <= 5 && x > 2 + inset && x < 13 - inset) return t == T_WBUCKET ? col3(55, 105, 235, 0.9f + n * 0.2f, 255) : col3(70, 72, 80, 1.0f, 255);
        float m = x < 6 ? 1.12f : (x > 10 ? 0.72f : 0.92f);
        return col3(196, 198, 208, m + n * 0.06f, 255);
    }
    if (t == T_ZPORTAL) { /* mor-pembe girdap */
        float dx = x - 7.5f, dy = y - 7.5f, a = atan2f(dy, dx), d = sqrtf(dx * dx + dy * dy);
        float w = 0.5f + 0.5f * sinf(a * 3.0f + d * 0.8f);
        return col3((int)(150 + w * 80), (int)(40 + w * 50), 235, 0.55f + w * 0.6f + n * 0.25f, 255);
    }
    if (t == T_KEYCORE) { /* anahtar cekirdegi: obsidyen halka, elmas katman, parlayan mor cekirdek */
        float dx = x - 7.5f, dy = y - 7.5f, d = fabsf(dx) + fabsf(dy);
        if (d > 7.5f) return 0;
        if (d > 6.0f) return col3(40, 24, 66, 0.9f + n * 0.3f, 255);
        if (d > 4.2f) return col3(80, 230, 220, 0.8f + n * 0.3f + (dx + dy < 0 ? 0.25f : -0.1f), 255);
        if (d > 2.0f) return col3(150, 70, 240, 0.9f + n * 0.2f, 255);
        return col3(255, 240, 255, 1.0f, 255);
    }
    if (t == T_EARTHCORE) { /* dunya cekirdegi: kita kabugu (yesil/mavi), erimis manto (turuncu), parlayan sari cekirdek */
        float dx = x - 7.5f, dy = y - 7.5f, d = sqrtf(dx * dx + dy * dy);
        if (d > 7.4f) return 0;
        if (d > 6.4f) return col3(30, 20, 18, 0.9f + n * 0.3f, 255);
        if (d > 4.6f) return n > 0.5f ? col3(80, 170, 70, 0.85f + n * 0.3f, 255) : col3(50, 110, 220, 0.85f + n * 0.3f, 255);
        if (d > 2.6f) return col3(235, 90 + (int)(60 * n), 25, 0.9f + n * 0.25f, 255);
        return col3(255, 235, 140, 1.0f, 255);
    }
    if (t == T_REQORE) { /* koyu tas icinde mor damarlar */
        int v = ((x * 7 + y * 13) ^ (x * y)) % 11;
        if (v < 3) return v == 0 ? col3(255, 170, 255, 1.0f, 255) : col3(185, 45, 215, 0.9f + n * 0.2f, 255);
        return col3(52, 44, 62, 0.85f + n * 0.3f, 255);
    }
    if (t == T_REQIEM) { /* mor kristal */
        float dx = fabsf(x - 7.5f), dy = fabsf(y - 7.5f);
        if (dx * 1.5f + dy > 8.0f) return 0;
        return col3(x < 8 ? 235 : 160, x < 8 ? 110 : 40, 255, (y < 6 ? 1.0f : 0.8f) + n * 0.1f, 255);
    }
    if (t == T_TMAP) { /* parsomen: kesik yol ve kirmizi carpi */
        if (x < 1 || x > 14 || y < 2 || y > 13) return 0;
        if ((abs(x - 11) == abs(y - 5)) && abs(x - 11) <= 2) return col3(200, 30, 30, 1.0f, 255);
        if (abs(x + y - 15) < 1 && (x & 1) && x < 10) return col3(90, 60, 30, 1.0f, 255);
        int e = x == 1 || x == 14;
        return col3(e ? 165 : 224, e ? 130 : 195, e ? 80 : 135, 0.92f + n * 0.15f, 255);
    }
    if (t == T_KHAIR) { /* beyaz sac tutami: ustte altin bag, asagi dalgali teller */
        if (y >= 3 && y <= 4 && x >= 5 && x <= 10) return col3(215, 165, 45, 0.9f + n * 0.2f, 255);
        if (y < 1 || y > 14) return 0;
        float w = y < 3 ? 2.2f : 2.0f + (y - 4) * 0.42f, dx = x - 7.5f - sinf(y * 0.55f) * 1.3f;
        if (fabsf(dx) > w) return 0;
        int c = ((int)floorf(dx + 20) & 1) ? 246 : 202;
        return col3(c, c, c + 8, 0.95f + n * 0.08f, 255);
    }
    if (t == T_YKEY) { /* yeti anahtari: ustte altin halka, uzun govde, altta iki dis */
        float dx = x - 7.5f, dy = y - 4.5f, d = sqrtf(dx * dx + dy * dy);
        if (d < 3.9f && d > 1.7f) return col3(240, 200, 64, 0.9f + n * 0.2f, 255);
        if (x >= 7 && x <= 8 && y >= 8 && y <= 14) return col3(222, 178, 52, 0.9f + n * 0.2f, 255);
        if (x >= 9 && x <= 11 && y >= 11 && y <= 12) return col3(200, 158, 44, 0.9f + n * 0.2f, 255);
        if (x >= 9 && x <= 10 && y == 14) return col3(200, 158, 44, 0.9f + n * 0.2f, 255);
        return 0;
    }
    if (t == T_DCORE) { /* col cekirdegi: kum rengi cerceve icinde yesil girdapli kure */
        float dx = x - 7.5f, dy = y - 7.5f, d = sqrtf(dx * dx + dy * dy);
        if ((fabsf(dx) < 1.0f || fabsf(dy) < 1.0f) && d > 5.4f && d < 7.8f) return col3(225, 180, 80, 0.9f + n * 0.2f, 255);
        if (d > 6.4f) return 0;
        if (d > 5.2f) return col3(150, 110, 45, 0.9f + n * 0.2f, 255);
        if (d < 1.6f) return col3(245, 255, 190, 1.0f, 255);
        return sinf(atan2f(dy, dx) * 2 + d * 1.5f) > 0 ? col3(150, 245, 60, 0.9f + n * 0.2f, 255) : col3(30, 130, 45, 0.9f + n * 0.2f, 255);
    }
    if (t == T_FBOOK) { /* sac uzatma kitabi: mor kapak, altin sirt, cizgi cizgi acik gri sac teli, krem sayfa kenari */
        if (x < 3 || x > 12 || y < 2 || y > 13) return 0;
        if (x == 3 || x == 12 || y == 2 || y == 13) return col3(52, 24, 84, 0.9f + n * 0.2f, 255);
        if (x <= 4) return col3(205, 160, 45, 0.9f + n * 0.25f, 255);
        if (y >= 12) return col3(236, 226, 196, 0.95f + n * 0.1f, 255);
        for (int k = 0; k < 3; k++) {
            int ys = 4 + k * 3 + (int)floorf(sinf((x - 5) * 0.85f + k * 1.7f) * 1.2f + 0.5f);
            if (y == ys && x >= 5 && x <= 11) return col3(214, 214, 220, 0.95f + n * 0.15f, 255);
        }
        return col3(120, 56, 170, 0.85f + n * 0.3f, 255);
    }
    return 0;
}
static u32 tile_px(int t, int x, int y) {
    if (t == T_ICE) { /* buz: acik mavi, beyaz catlak cizgileri (T_FARM_D dagitimindan ONCE olmali) */
        float n = tz(t, x, y), n2 = tz(t + 70, x / 2, y / 2);
        int st = ((x + 2 * y + (int)(n2 * 6.0f)) % 7) == 0;
        return col3(st ? 214 : 160, st ? 238 : 205, 250, 0.92f + n * 0.14f, 255);
    }
    if (t >= T_FARM_D) return tile_px2(t, x, y);
    float n = tz(t, x, y), n2 = tz(t + 70, x / 2, y / 2), bl = tvn(t + 30, x, y);
    switch (t) {
    case T_GRASS_T: return col3(92, 150, 52, 0.72f + n * 0.25f + bl * 0.3f, 255);
    case T_GRASS_S: {
        int edge = 3 + (tz(t, x, 99) > 0.55f ? 1 : 0) + (tz(t, x, 98) > 0.8f ? 1 : 0);
        if (y < edge) return col3(92, 150, 52, 0.72f + n * 0.3f, 255);
        return col3(121, 86, 58, 0.76f + n * 0.3f + bl * 0.15f, 255); }
    case T_DIRT: {
        float m = 0.76f + n * 0.28f + bl * 0.2f;
        if (n2 > 0.93f) return col3(140, 140, 140, m, 255);
        return col3(121, 86, 58, m, 255); }
    case T_STONE: return stone_px(t, x, y);
    case T_COBBLE: {
        int row = y / 5, off = (row & 1) * 2, cx = (x + off) / 5;
        if (y % 5 == 4 || (x + off) % 5 == 4) return col3(70, 70, 70, 0.9f + n * 0.2f, 255);
        return col3(125, 125, 125, 0.72f + tz(t, cx, row) * 0.45f + n * 0.12f, 255); }
    case T_SAND: return col3(222, 208, 144, 0.85f + n * 0.14f + bl * 0.1f, 255);
    case T_GRAVEL: return col3(138, 128, 126, 0.62f + n2 * 0.5f + n * 0.25f, 255);
    case T_LOG_S: return col3(104, 80, 48, 0.6f + tz(t, x, 0) * 0.5f + n * 0.14f, 255);
    case T_LOG_T: {
        if (x < 1 || x > 14 || y < 1 || y > 14) return col3(104, 80, 48, 0.7f + n * 0.4f, 255);
        float dx = x - 7.5f, dy = y - 7.5f, d = sqrtf(dx * dx + dy * dy);
        int ring = (int)(d * 0.9f) & 1;
        return ring ? col3(175, 140, 88, 0.9f + n * 0.15f, 255) : col3(148, 114, 68, 0.9f + n * 0.15f, 255); }
    case T_LEAVES: {
        float m = 0.45f + n * 0.7f + bl * 0.3f;
        if (n2 > 0.86f) m *= 0.45f;
        return col3(52, 128, 34, m, 255); }
    case T_PLANKS: {
        int row = y / 4, jx = (row & 1) ? 5 : 11;
        if (y % 4 == 3 || x == jx) return col3(110, 82, 44, 0.9f + n * 0.15f, 255);
        return col3(172, 136, 82, 0.86f + tz(t, x / 4, row) * 0.22f + n * 0.1f, 255); }
    case T_WATER: {
        float w = sinf(x * 0.9f + y * 0.45f) * 0.5f + sinf(y * 1.1f - x * 0.3f) * 0.5f;
        return col3(46, 90, 215, 0.88f + w * 0.1f + n * 0.06f, 255); }
    case T_BEDROCK: {
        float m = 0.35f + n * 0.9f;
        if (n2 > 0.6f) m += 0.25f;
        return col3(85, 85, 85, m, 255); }
    case T_COAL: case T_IRON: case T_GOLD: case T_DIAM: {
        static const u8 OC[4][3] = {{28,28,30}, {214,172,142}, {245,210,60}, {86,228,220}};
        int k = t - T_COAL, hit = 0;
        for (int i = 0; i < 4; i++) {
            int cx = 2 + (int)(tz(t, i, 200) * 12), cy = 2 + (int)(tz(t, i, 201) * 12);
            int dx = x - cx, dy = y - cy;
            if (dx * dx + dy * dy <= 4 + (i & 1) && tz(t + 1, x, y) > 0.08f) hit = 1;
        }
        if (hit) return col3(OC[k][0], OC[k][1], OC[k][2], 0.85f + n * 0.3f, 255);
        return stone_px(t, x, y); }
    case T_GLASS:
        if (x == 0 || y == 0 || x == 15 || y == 15) return RGBA(215, 238, 248, 255);
        if ((x == y && x > 1 && x < 6) || (x == y + 1 && x > 2 && x < 6)) return RGBA(255, 255, 255, 170);
        return RGBA(200, 230, 240, 60);
    case T_BRICK: {
        int row = y / 4, off = (row & 1) * 4, cx = (x + off) / 8;
        if (y % 4 == 3 || (x + off) % 8 == 7) return col3(185, 180, 170, 0.9f + n * 0.15f, 255);
        return col3(150, 70, 55, 0.76f + tz(t, cx, row) * 0.3f + n * 0.12f, 255); }
    case T_SNOW: return col3(246, 249, 253, 0.96f + n * 0.04f - (n2 > 0.93f ? 0.06f : 0), 255);
    case T_TNT_S: {
        if (y >= 4 && y <= 10) {
            int gx = x - 2, gy = y - 5;
            if (gy >= 0 && gy < 5 && gx >= 0 && gx < 11 && (gx % 4) < 3) {
                static const int L3[3] = {29, 23, 29}; /* T N T */
                if ((GL[L3[gx / 4]] >> (14 - (gy * 3 + gx % 4))) & 1) return RGBA(40, 40, 40, 255);
            }
            return col3(228, 222, 206, 0.92f + n * 0.12f, 255);
        }
        if (y == 3 || y == 11) return col3(120, 30, 25, 1.0f, 255);
        return col3(204, 54, 44, 0.85f + n * 0.2f, 255); }
    case T_TNT_T:
        if (x >= 5 && x <= 10 && y >= 5 && y <= 10) return col3(70, 70, 70, 0.8f + n * 0.4f, 255);
        return col3(204, 54, 44, 0.85f + n * 0.2f, 255);
    case T_TNT_B: return col3(204, 54, 44, 0.7f + n * 0.2f, 255);
    case T_GLOW: return col3(255, 200, 100, 0.55f + n2 * 0.7f + n * 0.2f, 255);
    case T_BOOKS: {
        static const u8 PB[5][3] = {{150,40,40}, {40,90,150}, {50,130,60}, {140,100,40}, {110,60,130}};
        if (y == 0 || y == 7 || y == 8 || y == 15) return col3(172, 136, 82, 0.85f + n * 0.2f, 255);
        int shelf = y < 8 ? 0 : 1, pi = (int)(tz(t, x / 2 + shelf * 5, 5) * 5) % 5;
        float m = 0.8f + (((y + shelf) & 3) == 1 ? 0.2f : 0.0f) + n * 0.12f - (x & 1) * 0.12f;
        return col3(PB[pi][0], PB[pi][1], PB[pi][2], m, 255); }
    case T_PORK: case T_COOKED: {
        float dx = (x - 7.5f) / 6.2f, dy = (y - 8.0f) / 4.6f, d = dx * dx + dy * dy;
        int cook = t == T_COOKED;
        if (d > 1.0f) return 0;
        if (d > 0.72f) return cook ? col3(110, 60, 30, 1.0f, 255) : col3(200, 100, 105, 1.0f, 255);
        if (cook) return col3(160, 92, 50, (((x + y) & 3) == 0 ? 0.78f : 1.0f) * (0.9f + n * 0.2f), 255);
        if (d > 0.45f && (x + y) % 5 == 0) return col3(250, 235, 235, 1.0f, 255);
        return col3(236, 142, 146, 0.9f + n * 0.2f, 255); }
    case T_BENCH_T:
        if (x == 0 || y == 0 || x == 15 || y == 15 || x == 7 || x == 8 || y == 7 || y == 8) return col3(96, 66, 34, 0.9f + n * 0.2f, 255);
        return col3(172, 136, 82, 0.86f + n * 0.2f, 255);
    case T_BENCH_S:
        if (y < 3 || y > 12 || x == 0 || x == 15) return col3(96, 66, 34, 0.9f + n * 0.2f, 255);
        if (x >= 3 && x <= 7 && y >= 5 && y <= 6) return col3(190, 190, 200, 1.0f, 255);
        if (x >= 3 && x <= 4 && y >= 7 && y <= 10) return col3(120, 80, 40, 1.0f, 255);
        if (x >= 9 && x <= 13 && y >= 5 && y <= 6) return col3(120, 120, 130, 1.0f, 255);
        if (x == 11 && y >= 7 && y <= 11) return col3(120, 80, 40, 1.0f, 255);
        return col3(172, 136, 82, 0.86f + n * 0.2f, 255);
    case T_FURN_T:
        if (x >= 4 && x <= 11 && y >= 4 && y <= 11) return col3(35, 35, 38, 0.9f + n * 0.3f, 255);
        return cobble_px(t, x, y);
    case T_FURN_S:
        if (x >= 3 && x <= 12 && y >= 8 && y <= 13) {
            if (y == 13) return col3(200, 90, 30, 0.8f + n * 0.5f, 255);
            if (y == 10 && (x & 1)) return col3(60, 60, 64, 1.0f, 255);
            return col3(24, 24, 26, 0.9f + n * 0.3f, 255);
        }
        if (x >= 4 && x <= 11 && y >= 3 && y <= 4) return col3(30, 30, 32, 1.0f, 255);
        return cobble_px(t, x, y);
    case T_FIRE: {
        float hgt = (6.0f + tz(t, x, 7) * 8.0f) * (1.0f - fabsf(x - 7.5f) / 11.0f);
        int dy = 15 - y;
        if (dy < hgt - tz(t, x, y) * 2.5f) {
            if (dy < hgt * 0.3f) return RGBA(255, 244, 150, 240);
            if (dy < hgt * 0.65f) return RGBA(255, 170, 40, 235);
            return RGBA(230, 70, 20, 225);
        }
        return 0; }
    case T_FLINT: {
        float dx = x - 7.5f, dy = y - 8.5f;
        if (fabsf(dx) * 0.85f + fabsf(dy) * 0.7f > 5.2f - n * 0.8f) return 0;
        float m = 0.8f + n * 0.3f;
        if (dx + dy < -2.5f) m += 0.35f;
        if (dx + dy > 3.5f) m -= 0.25f;
        return col3(104, 108, 120, m, 255); }
    case T_INGOT_I: case T_INGOT_G: {
        int g = t == T_INGOT_G;
        int top = (y >= 5 && y <= 7 && x >= 4 + (7 - y) && x < 12 + (7 - y));
        int front = (y >= 8 && y <= 10 && x >= 4 && x < 12);
        int side = (x >= 12 && x < 14 && y >= 6 && y <= 10);
        if (!top && !front && !side) return 0;
        float m = 0.95f + n * 0.1f;
        if (top) return g ? col3(255, 236, 120, m, 255) : col3(236, 236, 242, m, 255);
        if (front) return g ? col3(226, 184, 52, m, 255) : col3(186, 186, 196, m, 255);
        return g ? col3(176, 132, 30, m, 255) : col3(140, 140, 150, m, 255); }
    case T_POWDER: {
        float w = (y - 5) * 0.9f;
        if (y < 5 || y > 13 || fabsf(x - 7.5f) > w) return 0;
        if (n > 0.9f) return col3(50, 50, 52, 1.0f, 255);
        return col3(120, 120, 124, 0.7f + n * 0.7f, 255); }
    case T_APPLE: {
        float dx = x - 8.0f, dy = y - 9.5f, d = dx * dx + dy * dy;
        if (y >= 3 && y <= 4 && x == 8) return col3(100, 70, 35, 1.0f, 255);
        if (y == 3 && x >= 9 && x <= 11) return col3(70, 170, 50, 1.0f, 255);
        if (d > 27.0f) return 0;
        if (d > 20.0f) return col3(130, 20, 20, 1.0f, 255);
        if (x == 6 && y == 7) return RGBA(255, 190, 190, 255);
        return col3(205, 35, 35, 0.9f + n * 0.15f - dx * 0.03f, 255); }
    case T_FSTEEL: {
        float dx = x - 5.5f, dy = y - 10.5f, d = sqrtf(dx * dx + dy * dy);
        if (d >= 2.6f && d <= 4.3f) return col3(190, 192, 202, 0.9f + n * 0.2f, 255);
        float fx = x - 11.0f, fy = y - 5.0f;
        if (fabsf(fx) * 0.9f + fabsf(fy) * 0.8f <= 3.2f) return col3(100, 104, 116, 0.85f + n * 0.3f + (fx + fy < -1 ? 0.3f : 0.0f), 255);
        if (x >= 7 && x <= 9 && y >= 8 && y <= 9) return col3(190, 192, 202, 0.95f, 255);
        return 0; }
    case T_STICK: return tool_px(4, 0, x, y);
    case T_TALLGRASS:
        for (int k = 0; k < 7; k++) {
            int hgt = 6 + (int)(tz(t, k, 31) * 9);
            float bx = 1.5f + k * 2.15f, lean = (tz(t, k, 32) - 0.5f) * 5.0f;
            int up = 15 - y;
            if (up < hgt) {
                float cx = bx + lean * up * up / (float)(hgt * hgt);
                if (fabsf(x - cx) < (up < hgt / 2 ? 0.95f : 0.55f)) return col3(84, 150, 46, 0.7f + up * 0.03f + n * 0.2f, 255);
            }
        }
        return 0;
    case T_ROSE: case T_DANDY: {
        int rose = t == T_ROSE;
        float dx = x - 7.5f, dy = y - (rose ? 4.5f : 6.5f), d = dx * dx + dy * dy;
        if (d <= (rose ? 12.0f : 8.0f)) {
            if (d < 2.0f) return rose ? col3(95, 10, 20, 1.0f, 255) : col3(215, 140, 20, 1.0f, 255);
            return rose ? col3(214, 36, 40, 0.8f + n * 0.35f, 255) : col3(248, 220, 40, 0.85f + n * 0.25f, 255);
        }
        if ((x == 7 || x == 8) && y >= 7) return col3(52, 122, 36, 0.8f + n * 0.3f, 255);
        if ((y == 11 && x >= 4 && x <= 6) || (y == 12 && x >= 5 && x <= 6) || (y == 10 && x >= 9 && x <= 11) || (y == 11 && x == 9))
            return col3(66, 145, 44, 0.85f + n * 0.25f, 255);
        return 0; }
    case T_CACT_S: {
        if (x == 0 || x == 15) return col3(24, 78, 30, 0.9f + n * 0.2f, 255);
        if ((x % 4) == 2 && ((y + x) % 5) == 0) return col3(225, 230, 180, 1.0f, 255);
        return col3(54, 134, 50, ((x % 4) == 0 ? 0.72f : 0.95f) + n * 0.15f, 255); }
    case T_CACT_T: {
        if (x == 0 || y == 0 || x == 15 || y == 15) return col3(24, 78, 30, 0.9f + n * 0.2f, 255);
        if (x == 3 || y == 3 || x == 12 || y == 12) return col3(130, 180, 90, 0.9f + n * 0.15f, 255);
        return col3(66, 148, 58, 0.85f + n * 0.2f, 255); }
    case T_SANDST_S: {
        float m = 0.9f + n * 0.12f;
        if (y == 3 || y == 12) return col3(176, 160, 104, m, 255);
        if (y < 3) return col3(228, 216, 156, m, 255);
        if (y > 12) return col3(196, 180, 120, m + bl * 0.1f, 255);
        return col3(214, 199, 138, m - (((x + y * 3) % 11) == 0 ? 0.14f : 0.0f), 255); }
    case T_SANDST_T:
        if (x == 0 || y == 0 || x == 15 || y == 15) return col3(194, 178, 120, 0.95f + n * 0.1f, 255);
        return col3(222, 209, 148, 0.9f + n * 0.12f, 255);
    case T_WOOL: {
        float curl = sinf((x + tz(t, x / 3, y / 3) * 4) * 1.4f) * sinf((y + tz(t + 5, x / 3, y / 3) * 4) * 1.4f);
        return col3(232, 231, 224, 0.91f + curl * 0.07f + n * 0.05f, 255); }
    case T_SHEARS: {
        /* iki capraz agiz + iki halka sap */
        float px = x + 0.5f, py = y + 0.5f;
        for (int k = 0; k < 2; k++) {
            float mx = k ? 16.0f - px : px;
            float along = (mx - 4.0f) * 0.60f + (11.0f - py) * 0.80f, side = (mx - 4.0f) * 0.80f - (11.0f - py) * 0.60f;
            if (along > -0.5f && along < 11.5f && fabsf(side) < 1.35f - along * 0.07f)
                return col3(k ? 168 : 210, k ? 170 : 212, k ? 182 : 224, 0.92f + n * 0.12f, 255);
            float r = sqrtf((mx - 3.8f) * (mx - 3.8f) + (py - 12.4f) * (py - 12.4f));
            if (r >= 1.3f && r <= 3.0f) return col3(150, 44, 40, 0.9f + n * 0.2f, 255);
        }
        return 0; }
    case T_BED_TF:
        if (x == 0 || x == 15) return col3(120, 24, 28, 0.95f + n * 0.1f, 255);
        if (y <= 1) return col3(226, 222, 210, 0.95f + n * 0.08f, 255);
        return col3(176, 36, 40, 0.88f + n * 0.12f + (((x + y) % 6) == 0 ? 0.1f : 0.0f), 255);
    case T_BED_TH:
        if (x == 0 || x == 15) return col3(120, 24, 28, 0.95f + n * 0.1f, 255);
        if (y >= 1 && y <= 7 && x >= 2 && x <= 13) return col3(244, 242, 236, (y == 7 || x == 13 ? 0.84f : 0.97f) + n * 0.05f, 255);
        if (y <= 10) return col3(214, 210, 198, 0.95f + n * 0.08f, 255);
        return col3(176, 36, 40, 0.88f + n * 0.12f, 255);
    case T_BED_SF: case T_BED_SH:
        if (y < 7) {
            if (t == T_BED_SH && y < 4) return col3(232, 228, 218, 0.9f + n * 0.1f, 255);
            return col3(158, 30, 34, 0.9f + n * 0.14f - y * 0.02f, 255);
        }
        if (y < 12) return col3(150, 112, 66, 0.85f + n * 0.2f - (y == 11 ? 0.2f : 0.0f), 255);
        if (x < 3 || x > 12) return col3(100, 72, 40, 0.9f + n * 0.2f, 255);
        return 0;
    case T_BED_ICON:
        if (y >= 4 && y <= 11 && x >= 0 && x <= 1) return col3(110, 80, 46, 1.0f, 255);
        if (y >= 5 && y <= 7 && x >= 2 && x <= 5) return col3(244, 242, 236, y == 7 ? 0.85f : 1.0f, 255);
        if (y >= 6 && y <= 9 && x >= 2) return col3(180, 36, 40, 0.9f + n * 0.15f + (y == 6 ? 0.15f : 0.0f), 255);
        if (y >= 10 && y <= 11 && x >= 2) return col3(150, 112, 66, 0.9f + n * 0.15f, 255);
        if (y >= 12 && y <= 13 && (x <= 1 || x >= 14)) return col3(100, 72, 40, 1.0f, 255);
        return 0;
    case T_SBRICK: {
        int row = y / 8, jx = row ? 3 : 11;
        if (y % 8 == 7 || x == jx) return col3(72, 72, 74, 0.9f + n * 0.2f, 255);
        float m = 0.9f + n * 0.14f + bl * 0.12f;
        if (y % 8 == 0 || x == (jx + 1) % 16) m += 0.18f;
        if (y % 8 == 6) m -= 0.14f;
        return col3(126, 126, 128, m, 255); }
    default:
        if (t >= T_TOOL && t < T_TOOL + 16) return tool_px((t - T_TOOL) / 4, (t - T_TOOL) % 4, x, y);
        if (t == T_BOW) { /* kavisli govde ve kiris */
            float d = sqrtf((x - 1.0f) * (x - 1.0f) + (y - 14.0f) * (y - 14.0f));
            if (d > 11.0f && d < 13.4f && x >= 1 && y <= 14) return col3(150, 98, 50, d > 12.2f ? 0.8f : 1.1f, 255);
            if (abs(x - y + 1) < 1 && x > 1 && x < 13) return col3(225, 225, 225, 1.0f, 255);
            return 0;
        }
        if (t == T_ARROW || t == T_REQARROW) {
            int a = x + y - 15, r = t == T_REQARROW;
            if (x >= 11 && y <= 4 && x - y >= 7) return col3(r ? 230 : 190, r ? 70 : 195, r ? 255 : 205, 1.0f, 255); /* uc */
            if (x <= 5 && y >= 10 && abs(a) <= 3) return col3(r ? 160 : 235, r ? 60 : 235, r ? 200 : 235, 1.0f, 255); /* tuy */
            if (abs(a) < 1 && x > 1) return col3(140, 95, 50, 1.0f, 255);
            return 0;
        }
        if (t == T_DSTONE) { /* orumcek agiyla kaplanmis gri tas */
            float dx = x - 7.5f, dy = y - 8.0f, d = sqrtf(dx * dx + dy * dy), nz = tz(t, x, y);
            int web = d < 7.6f && (fabsf(dx) < 0.55f || fabsf(dy) < 0.55f || fabsf(dx - dy) < 0.75f || fabsf(dx + dy) < 0.75f || fabsf(d - 3.0f) < 0.5f || fabsf(d - 5.4f) < 0.5f);
            if (web) return col3(238, 238, 232, 0.92f + nz * 0.12f, 255);
            if (d < 6.2f + (nz - 0.5f) * 1.4f) return col3(122, 120, 116, 0.78f + nz * 0.4f + (dy < -1.5f ? 0.12f : 0.0f), 255);
            return 0;
        }
        if (t == T_BSWORD) return sword_px(4, x, y); /* kemik beyazi kilic */
        if (t == T_SPIN) { /* dort kanatli bicak */
            float dx = x - 7.5f, dy = y - 7.5f, d = sqrtf(dx * dx + dy * dy);
            if (d < 2.2f) return d < 1.1f ? col3(60, 60, 70, 1.0f, 255) : col3(215, 165, 45, 1.0f, 255);
            float a = atan2f(dy, dx) + d * 0.22f;
            if (d < 7.6f && cosf(a * 4) > 0.35f + d * 0.04f) return col3(200, 210, 225, cosf(a * 4) > 0.85f ? 1.15f : 0.85f, 255);
            return 0;
        }
        if (t >= T_CRACK && t < T_CRACK + 8) {
            int st = t - T_CRACK;
            float a = fabsf(tvn(t, x + 0.5f, y + 0.5f) - 0.5f), b = fabsf(tvn(t + 20, x + 0.5f, y + 0.5f) - 0.5f);
            float th = 0.012f + st * 0.006f;
            if (a < th || b < th) return RGBA(25, 25, 25, 210);
        }
        return 0;
    }
}
/* atlas ve ikonlar PSP doku onbellegi icin "swizzle" edilir (cizim belirgin sekilde hizlanir) */
static void swizzle(u32 *out, const u32 *in, int w, int h) {
    int wb = w * 4;
    u8 *o = (u8 *)out;
    const u8 *s = (const u8 *)in;
    for (int j = 0; j < h; j++)
        for (int i = 0; i < wb; i += 4) {
            int idx = ((j / 8) * (wb / 16) + i / 16) * 128 + (j % 8) * 16 + (i % 16);
            memcpy(o + idx, s + j * wb + i, 4);
        }
}

/* ---------------- envanter ikonlari: izometrik blok ve esya resimleri ---------------- */
#define ICW 512 /* PSP en fazla 512x512 doku alir: 16 sutun x 16 satir = 256 ikon hucresi */
#define ICH 512
#define ICC (ICW / 32) /* satirdaki hucre sayisi */
#define ICO 24 /* ikon boyutu; her ikon 32x32 hucrede durur */
static u32 __attribute__((aligned(16))) icons[ICW * ICH];
static u32 texwork[ICW * ICH];
static u32 atlas_lin[ATW * ATH];
_Static_assert(STAIRC < 128, "ikon atlasi 128 kimlik alir (merdiven yonleri ikon istemez)");
_Static_assert(EARTHCORE == 125 && STAIRW == 126, "kayit dosyalari bu kimliklere bagli (yeni bloklar sona eklenir, eski kimlikler degismedi)");

static u32 tile_at(int t, float u, float v) {
    int x = (int)(u * 16.0f), y = (int)(v * 16.0f);
    if (x < 0) x = 0;
    if (x > 15) x = 15;
    if (y < 0) y = 0;
    if (y > 15) y = 15;
    return atlas_lin[((t >> 3) * 16 + y) * ATW + (t & 7) * 16 + x];
}
static int flat_icon(u8 id) { return !is_block(id) || is_plant(id) || is_bed(id) || is_door(id) || is_stair(id) || id == FIRE; }
/* duz cizilen (kup olmayan) seylerin dokusu */
static int flat_tile(u8 id) { return is_bed(id) ? T_BED_ICON : (is_door(id) ? T_DOOR_ICON : (is_stair(id) ? (stair_mat(id) ? T_STAIRC_ICON : T_STAIRW_ICON) : (is_block(id) ? TILE[id][1] : item_tile(id)))); }
static u32 shade_px(u32 c, float m) {
    return col3(c & 255, (c >> 8) & 255, (c >> 16) & 255, m, (c >> 24) & 255);
}
/* ikonun (x,y) noktasindaki rengi */
static u32 icon_sample(u8 id, float x, float y) {
    if (flat_icon(id)) {
        return tile_at(flat_tile(id), x / ICO, y / ICO);
    }
    /* ust yuz */
    float a = ((x - 12.0f) / 11.0f + (y - 0.5f) / 5.75f) * 0.5f;
    float b = ((y - 0.5f) / 5.75f - (x - 12.0f) / 11.0f) * 0.5f;
    if (a >= 0 && a < 1 && b >= 0 && b < 1) {
        u32 c = tile_at(TILE[id][0], a, b);
        return shade_px(c, 1.08f);
    }
    if (x >= 1 && x < 12) { /* sol yuz */
        float u = (x - 1.0f) / 11.0f, v = (y - 6.25f - 5.75f * u) / 11.5f;
        if (v >= 0 && v < 1) return shade_px(tile_at(is_chest(id) ? T_CHEST_F : TILE[id][1], u, v), 0.80f);
    }
    if (x >= 12 && x < 23) { /* sag yuz */
        float u = (x - 12.0f) / 11.0f, v = (y - 12.0f + 5.75f * u) / 11.5f;
        if (v >= 0 && v < 1) return shade_px(tile_at(TILE[id][1], u, v), 0.60f);
    }
    return 0;
}
static int icon_cell(int id) { return id == YKEY ? DOOR + 4 : id == FBOOK ? DOOR + 1 : (id == KHAIR ? DOOR + 2 : (id == DCORE ? DOOR + 3 : (id >= REQORE ? 160 + id - REQORE : id))); } /* REQORE ve sonrasi (esyalar, BUZ) 160'tan baslayan hucrelere */
static void gen_icons(void) {
    memset(texwork, 0, sizeof(texwork));
    for (int id = 1; id < NB; id++) {
        int slot = icon_cell(id);
        if (slot >= ICC * (ICH / 32) || (id > DOOR && id <= DOOR_LAST)) continue;
        u32 *cell = texwork + (slot / ICC) * 32 * ICW + (slot % ICC) * 32;
        for (int py = 0; py < ICO; py++)
            for (int px = 0; px < ICO; px++) {
                int r = 0, g = 0, b = 0, a = 0;
                for (int sy = 0; sy < 3; sy++)
                    for (int sx = 0; sx < 3; sx++) {
                        u32 c = icon_sample(id, px + (sx + 0.5f) / 3.0f, py + (sy + 0.5f) / 3.0f);
                        int ca = c >> 24;
                        r += (c & 255) * ca; g += ((c >> 8) & 255) * ca; b += ((c >> 16) & 255) * ca; a += ca;
                    }
                if (!a) continue;
                int al = a / 9;
                if (id == GLASS && al < 110) al = 110; /* cam envanterde secilebilsin */
                cell[py * ICW + px] = RGBA(r / a, g / a, b / a, al);
            }
        if (flat_icon(id)) { /* esyalara koyu dis cizgi */
            static u8 edge[ICO * ICO];
            for (int py = 0; py < ICO; py++)
                for (int px = 0; px < ICO; px++) {
                    int near_ = 0;
                    if ((cell[py * ICW + px] >> 24) < 40) {
                        if (px > 0 && (cell[py * ICW + px - 1] >> 24) > 150) near_ = 1;
                        if (px < ICO - 1 && (cell[py * ICW + px + 1] >> 24) > 150) near_ = 1;
                        if (py > 0 && (cell[(py - 1) * ICW + px] >> 24) > 150) near_ = 1;
                        if (py < ICO - 1 && (cell[(py + 1) * ICW + px] >> 24) > 150) near_ = 1;
                    }
                    edge[py * ICO + px] = near_;
                }
            for (int py = 0; py < ICO; py++)
                for (int px = 0; px < ICO; px++)
                    if (edge[py * ICO + px]) cell[py * ICW + px] = RGBA(10, 10, 14, 190);
        }
    }
    swizzle(icons, texwork, ICW, ICH);
}

/* uzak bloklar icin: her karo tek renk (8x32 piksel, ayni UV'ler kullanilir) */
#define FLAT_DIST 32.0f
static u32 __attribute__((aligned(16))) flat_tex[16 * 32];
static void gen_flat(void) {
    for (int t = 0; t < T_END; t++) {
        u32 r = 0, g = 0, b = 0, a = 0;
        for (int i = 0; i < 256; i++) {
            u32 c = atlas_lin[((t >> 3) * 16 + i / 16) * ATW + (t & 7) * 16 + i % 16], ca = c >> 24;
            r += (c & 255) * ca; g += ((c >> 8) & 255) * ca; b += ((c >> 16) & 255) * ca; a += ca;
        }
        if (!a) continue;
        u32 al = a / 256;
        flat_tex[(t >> 3) * 16 + (t & 7)] = RGBA(r / a, g / a, b / a, al > 127 ? 255 : al);
    }
}
static void gen_tex(void) {
    for (int t = 0; t < T_END; t++)
        for (int y = 0; y < 16; y++)
            for (int x = 0; x < 16; x++)
                atlas_lin[((t >> 3) * 16 + y) * ATW + (t & 7) * 16 + x] = tile_px(t, x, y);
    swizzle(atlas, atlas_lin, ATW, ATH);
    gen_flat();
    gen_icons();
    sceKernelDcacheWritebackAll();
}
/* su karosu zamanla yeniden uretilir (yalnizca 256 piksel) */
static void anim_water(float t) {
    static float next;
    if (t < next) return;
    next = t + 0.11f;
    u8 *o = (u8 *)atlas;
    const float k = PI / 8.0f; /* 16 pikselde bir tam dalga: karolar kesintisiz birlesir */
    for (int y = 0; y < 16; y++)
        for (int x = 0; x < 16; x++) {
            float w = sinf(2 * y * k + sinf(x * k + t * 1.3f) * 1.7f + t * 1.8f) * 0.75f + sinf(2 * x * k - t * 1.1f + y * k) * 0.25f;
            float m = 0.90f + w * 0.08f + tz(T_WATER, x, y) * 0.04f + (w > 0.78f ? 0.16f : 0);
            u32 c = LIGHTW ? col3(44, 168, 226, m, 255) : col3(46, 90, 215, m, 255); /* aydinlik dunyada turkuaz deniz */
            int bx = ((T_WATER & 7) * 16 + x) * 4, by = (T_WATER >> 3) * 16 + y;
            int idx = ((by / 8) * (ATW * 4 / 16) + bx / 16) * 128 + (by % 8) * 16 + (bx % 16);
            memcpy(o + idx, &c, 4);
        }
    sceKernelDcacheWritebackRange(atlas, sizeof(atlas));
}
static void anim_lava(float t) {
    static float next;
    if (t < next) return;
    next = t + 0.16f;
    u8 *o = (u8 *)atlas;
    const float k = PI / 8.0f;
    for (int y = 0; y < 16; y++)
        for (int x = 0; x < 16; x++) {
            float w = sinf(2 * y * k + sinf(x * k + t * 0.7f) * 1.5f + t * 0.9f) * 0.6f + sinf(2 * x * k - t * 0.6f + y * k) * 0.4f;
            float m = 0.92f + w * 0.14f + tz(T_LAVA, x, y) * 0.10f;
            u32 c = w > 0.72f ? col3(255, 232, 110, 1.0f, 255) : (w > 0.2f ? col3(255, 150, 30, m, 255) : (w < -0.55f ? col3(160, 40, 10, m, 255) : col3(236, 88, 14, m, 255)));
            int bx = ((T_LAVA & 7) * 16 + x) * 4, by = (T_LAVA >> 3) * 16 + y;
            int idx = ((by / 8) * (ATW * 4 / 16) + bx / 16) * 128 + (by % 8) * 16 + (bx % 16);
            memcpy(o + idx, &c, 4);
        }
    sceKernelDcacheWritebackRange(atlas, sizeof(atlas));
}
static void bind_atlas(void) {
    sceGuTexMode(GU_PSM_8888, 0, 0, 1);
    sceGuTexImage(0, ATW, ATH, ATW, atlas);
}
static void bind_icons(void) {
    sceGuTexMode(GU_PSM_8888, 0, 0, 1);
    sceGuTexImage(0, ICW, ICH, ICW, icons);
}
static void setup_tex(void) {
    bind_atlas();
    sceGuTexFunc(GU_TFX_MODULATE, GU_TCC_RGBA);
    sceGuTexFilter(GU_NEAREST, GU_NEAREST);
    sceGuTexWrap(GU_CLAMP, GU_CLAMP);
    sceGuTexScale(1.0f, 1.0f);
    sceGuTexOffset(0.0f, 0.0f);
    sceGuAlphaFunc(GU_GREATER, 0, 0xff);
    sceGuEnable(GU_ALPHA_TEST);
}

/* ---------------- bolum (16x16x16) mesh sistemi ---------------- */
#define NSY (WY / CS)
#define NSEC (NCX * NSY * NCZ)
#define SIDX(sx,sy,sz) (((sy) * NCZ + (sz)) * NCX + (sx))
/* 12 baytlik sikistirilmis kose: eski 24 baytlik bicimin yarisi */
typedef struct { unsigned short u, v, c; short x, y, z; } VC;
#define VTC (GU_TEXTURE_16BIT|GU_COLOR_5650|GU_VERTEX_16BIT|GU_TRANSFORM_3D)
#define VTW (GU_TEXTURE_16BIT|GU_COLOR_4444|GU_VERTEX_16BIT|GU_TRANSFORM_3D)
typedef struct {
    void *mem;
    VC *op, *tr;
    unsigned short *opi, *tri;
    int grp[9];          /* opak indeks baslangiclari: 0..5 yuz yonu, 6 ozel bloklar, 7 bitkiler, 8 toplam */
    int ntr, bytes;
    u8 conn[6];          /* bir yuzden girince hangi yuzlerden gorulebilir */
    u8 built, dirty, urgent, conn_dirty;
    float seen;
} Sec;
static Sec sec[NSEC];
static int mesh_bytes, full_build = 1;
static float mesh_far = 999.0f, mesh_low_t; /* bellek yetmezse gorus kisalir (delik yerine sis) */

static void free_sec(Sec *s) {
    if (s->mem) { free(s->mem); mesh_bytes -= s->bytes; }
    s->mem = NULL; s->op = s->tr = NULL; s->opi = s->tri = NULL;
    memset(s->grp, 0, sizeof(s->grp));
    s->ntr = s->bytes = 0; s->built = 0; s->dirty = 1;
}
/* dunya degisince: her sey silinir, gorunenler ihtiyac oldukca uretilir */
static void rebuild_all(void) {
    for (int i = 0; i < NSEC; i++) { free_sec(&sec[i]); sec[i].conn_dirty = 1; sec[i].urgent = 0; sec[i].seen = 0; }
    full_build = 1; mesh_far = 999.0f; mesh_low_t = 0;
}

static void update_top(int x, int z) {
    for (int y = WY - 1; y >= 0; y--)
        if (blocks_light(world[IDX(x, y, z)])) { topy[x + WX * z] = y; return; }
    topy[x + WX * z] = -1;
}
static int lit(int x, int y, int z) {
    if (y >= WY || x < 0 || z < 0 || x >= WX || z >= WZ) return 1;
    return y > topy[x + WX * z];
}
static void mark_box(int x0, int y0, int z0, int x1, int y1, int z1, int urgent) {
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (z0 < 0) z0 = 0;
    if (x1 > WX - 1) x1 = WX - 1;
    if (y1 > WY - 1) y1 = WY - 1;
    if (z1 > WZ - 1) z1 = WZ - 1;
    for (int sy = y0 / CS; sy <= y1 / CS; sy++)
        for (int sz = z0 / CS; sz <= z1 / CS; sz++)
            for (int sx = x0 / CS; sx <= x1 / CS; sx++) {
                Sec *s = &sec[SIDX(sx, sy, sz)];
                s->dirty = 1;
                if (urgent) s->urgent = 1;
            }
}
enum { FS_IDLE, FS_WAKE, FS_FIGHT, FS_DYING, FS_SINK, FS_DONE }; /* KURUCU BABA boss durumu */
typedef struct { int on, stage, hit; float x, y, z, sx, sy, sz, tx, tz, t; } FPil;
typedef struct { int on; float x, y, z, vx, vy, vz, hx, hy, hz, life; } FDeb;
typedef struct {
    int state, req, cx, cz, g, atk, phase2, nvol, sweeps, hitFlag, last;
    float hp, t, at, cool, hurt, shk, shake, hair, wa, wa0, wdir, sinkT;
    FPil pil[4]; FDeb deb[26];
} FBoss;
static FBoss fbs;
static int ex_scanned, ws_on, plk_on, plk_x, plk_y, plk_z; static float ws_t, plk_beacon; /* beyaz heykel ve lunapark */
static int fb_ok, fb_have; static float fb_scanT, fb_chkT; /* fb_have: kaide bulundu (heykel var) */
static int founder_target(int hit, int x, int y, int z, float dist, float *out);
static void founder_hit(float dmg);
static void mtn_cross(int to); /* DAG BOLGESI */
static int yt_aim_bed(void); static void yt_use_wake(void); static void yt_noise(int x, int y, int z, float amt); static int yt_target(float *out); static void yt_hit(float dmg); static void yt_arrow(Arrow *a); static void yt_abort(void); static void yt_reset(void); static void draw_yt(void); static int yt_knock(int x, int y, int z); static int yt_isdoor(int x, int y, int z); static int yt_gift_ready(void); static int yt_gift(u8 id); static int yt_seated(void); static int yd_isdoor(int x, int y, int z); static void yd_use(void); /* YETI */
static int sd_target(float *out); static void sd_hit(float dmg); static void sd_arrow(Arrow *a); /* KUM DINOZORU */
static int sd_try_start(int x, int y, int z); static void sd_abort(void); static void sd_reset(void); static void draw_sd(void);
static int fb_on, fb_near, fb_x, fb_y, fb_z; static float fb_last; /* KURUCU BABA kitabi (yakindaki altin kaide) */
static int net_on, net_edit_hook; /* LAN: oyuncunun yaptigi blok degisiklikleri yayinlanir */
static void net_on_block(int x, int y, int z, u8 b);
static int net_count(void);
static int sb_bg; /* 1: arka plan degisikligi (su, ekin); mesh butce icinde yenilenir */
static void block_changed(int x, int y, int z, u8 was, u8 now);
static void sb(int x, int y, int z, u8 b) {
    if (!inb(x, y, z) || world[IDX(x, y, z)] == b) return;
    int old = topy[x + WX * z];
    u8 was = world[IDX(x, y, z)];
    world[IDX(x, y, z)] = b;
    if (net_edit_hook) net_on_block(x, y, z, b);
    update_top(x, z);
    int now = topy[x + WX * z];
    mark_box(x - 1, y - 1, z - 1, x + 1, y + 1, z + 1, !sb_bg);
    sec[SIDX(x / CS, y / CS, z / CS)].conn_dirty = 1;
    if (now != old) /* golge degisti: alttaki bolumler de yenilenir */
        mark_box(x - 1, (now < old ? now : old) - 1, z - 1, x + 1, (now > old ? now : old) + 1, z + 1, 0);
    block_changed(x, y, z, was, b);
}

static const int FN[6][3] = {{1,0,0},{-1,0,0},{0,1,0},{0,-1,0},{0,0,1},{0,0,-1}};
static const int FC[6][4][3] = {
    {{1,0,0},{1,1,0},{1,1,1},{1,0,1}},
    {{0,0,1},{0,1,1},{0,1,0},{0,0,0}},
    {{0,1,0},{0,1,1},{1,1,1},{1,1,0}},
    {{0,0,1},{0,0,0},{1,0,0},{1,0,1}},
    {{0,0,1},{1,0,1},{1,1,1},{0,1,1}},
    {{1,0,0},{0,0,0},{0,1,0},{1,1,0}}
};
static const float FSH[6] = {0.78f, 0.78f, 1.0f, 0.5f, 0.88f, 0.88f};

static int see_through(u8 n) { return n == AIR || n == FIRE || is_custom(n) || is_hidden(n) || n == ZPORTAL; }
static int vis(u8 b, u8 n) {
    if (b == ZPORTAL) return n == AIR || n == FIRE || is_water(n) || is_custom(n);
    if (is_water(b)) return see_through(n);
    if (b == FIRE) return n == AIR || is_water(n) || n == GLASS || n == LEAVES || is_custom(n);
    if (b == GLASS) return see_through(n) || is_water(n) || n == LEAVES;
    if (b == LEAVES) return see_through(n) || is_water(n) || n == GLASS;
    if (b == LAVA) return see_through(n) || is_water(n) || n == GLASS || n == LEAVES;
    return see_through(n) || is_water(n) || n == LAVA || n == GLASS || n == LEAVES;
}
/* su yuzeyi yuksekligi (256 = tam blok) */
static int water_h(u8 b) { return (b == WATER || b == WFALL) ? 224 : (b - WFLOW + 1) * 28; }
/* (x,z) kosesini paylasan dort hucrenin ortalamasi: akan su egimli ve kesintisiz gorunur */
static int water_corner(int x, int y, int z) {
    int sum = 0, w = 0;
    for (int dz = -1; dz <= 0; dz++)
        for (int dx = -1; dx <= 0; dx++) {
            if (is_water(gb(x + dx, y + 1, z + dz))) return 256;
            u8 b = gb(x + dx, y, z + dz);
            if (is_water(b)) { int k = (b == WATER || b == WFALL) ? 5 : 1; sum += water_h(b) * k; w += k; }
            else if (!solid_b(b)) w++;
        }
    return w ? sum / w : 224;
}
static u32 mk(const u8 *c, float s, int a) {
    int r = (int)(c[0] * s), g = (int)(c[1] * s), b = (int)(c[2] * s);
    if (r > 255) r = 255;
    if (g > 255) g = 255;
    if (b > 255) b = 255;
    return RGBA(r, g, b, a);
}

/* kose basina ortam golgelemesi (ambient occlusion) */
static float ao_at(int x, int y, int z, int f, int k) {
    const int *n = FN[f], *p = FC[f][k];
    int ax = n[0] ? 0 : (n[1] ? 1 : 2), b1 = (ax + 1) % 3, b2 = (ax + 2) % 3;
    int d1[3] = {0, 0, 0}, d2[3] = {0, 0, 0};
    d1[b1] = p[b1] ? 1 : -1; d2[b2] = p[b2] ? 1 : -1;
    int bx = x + n[0], by = y + n[1], bz = z + n[2];
    int s1 = blocks_light(gb(bx + d1[0], by + d1[1], bz + d1[2]));
    int s2 = blocks_light(gb(bx + d2[0], by + d2[1], bz + d2[2]));
    int c = blocks_light(gb(bx + d1[0] + d2[0], by + d1[1] + d2[1], bz + d1[2] + d2[2]));
    int lvl = (s1 && s2) ? 0 : 3 - (s1 + s2 + c);
    static const float AOV[4] = {0.55f, 0.72f, 0.86f, 1.0f};
    return AOV[lvl];
}

/* gecici mesh tamponlari */
#define MAXQ_OP 16000
#define MAXQ_TR 6000
static VC tmp_op[MAXQ_OP * 4], tmp_tr[MAXQ_TR * 4];
static unsigned short tmp_opi[MAXQ_OP * 6], tmp_tri[MAXQ_TR * 6];
typedef struct { VC *v; unsigned short *ix; int nv, ni, maxv, maxi; } MB;

/* karanlik dunyada her sey mor-siyah bir tona boyanir */
#define DIM_R (cur_dim == 2 ? 0.66f : (cur_dim == 3 ? 0.68f : 0.34f))
#define DIM_G (cur_dim == 2 ? 0.24f : (cur_dim == 3 ? 0.60f : 0.25f))
#define DIM_B (cur_dim == 2 ? 0.20f : (cur_dim == 3 ? 0.84f : 0.50f))
static unsigned short lum565(float s) {
    int l = (int)(s * 255.0f);
    if (l > 255) l = 255;
    int r = l, g = l, b = l;
    if (DARKDIM) { r = (int)(l * DIM_R); g = (int)(l * DIM_G); b = (int)(l * DIM_B); }
    return (unsigned short)((r >> 3) | ((g >> 2) << 5) | ((b >> 3) << 11));
}
static unsigned short lum4444(float s, int a) {
    int l = (int)(s * 255.0f);
    if (l > 255) l = 255;
    int r = l, g = l, b = l;
    if (DARKDIM) { r = (int)(l * DIM_R); g = (int)(l * DIM_G); b = (int)(l * DIM_B); }
    return (unsigned short)((r >> 4) | ((g >> 4) << 4) | ((b >> 4) << 8) | ((a >> 4) << 12));
}

static void emit_face(MB *m, int x, int y, int z, int f, u8 b, int trans) {
    if (m->nv + 4 > m->maxv || m->ni + 6 > m->maxi) return;
    int nx = x + FN[f][0], ny = y + FN[f][1], nz = z + FN[f][2];
    float var = 0.92f + (hsh(x, y, z) & 7) * 0.012f;
    float lt = lit(nx, ny, nz) ? 1.0f : 0.5f;
    if (b == GLOW || b == FIRE || b == MAGMA || b == CRYOBS || b == ZPORTAL || b == LAVA) lt = DARKDIM ? 2.2f : 1.25f;
    float sh = FSH[f] * lt * var;
    int water = is_water(b);
    int tile = TILE[b][f == 2 ? 0 : (f == 3 ? 2 : 1)];
    float ao[4];
    for (int k = 0; k < 4; k++) ao[k] = (trans || b == GLOW || b == MAGMA || b == LAVA) ? 1.0f : ao_at(x, y, z, f, k);
    /* PSP'de on yuz saat yonundedir; indeksler buna gore dizilir */
    static const int T0[6] = {0, 2, 1, 0, 3, 2}, T1[6] = {1, 3, 2, 1, 0, 3};
    const int *T = (ao[1] + ao[3] > ao[0] + ao[2]) ? T1 : T0;
    int base = m->nv;
    for (int k = 0; k < 4; k++) {
        float u, v;
        face_uvp(f, FC[f][k], tile, &u, &v);
        VC *p = &m->v[m->nv++];
        p->u = (unsigned short)(u * 32768.0f + 0.5f);
        p->v = (unsigned short)(v * 32768.0f + 0.5f);
        p->c = trans ? lum4444(sh * ao[k], water ? 170 : (b == ZPORTAL ? 150 : 255)) : lum565(sh * ao[k]);
        int top = FC[f][k][1] ? (water ? water_corner(x + FC[f][k][0], y, z + FC[f][k][2]) : ((b == LAVA && gb(x, y + 1, z) != LAVA) ? 240 : 256)) : 0;
        p->x = ((x & (CS - 1)) + FC[f][k][0]) * 256;
        p->y = (y & (CS - 1)) * 256 + top;
        p->z = ((z & (CS - 1)) + FC[f][k][2]) * 256;
    }
    for (int t = 0; t < 6; t++) m->ix[m->ni++] = base + T[t];
}

/* cim ve cicekler: carpraz iki duzlem */
static void emit_plant(MB *m, int x, int y, int z, u8 b) {
    static const short P[2][4][2] = {
        {{36, 36}, {36, 36}, {220, 220}, {220, 220}},
        {{36, 220}, {36, 220}, {220, 36}, {220, 36}}
    };
    static const int VY[4] = {0, 1, 1, 0}, VU[4] = {0, 0, 1, 1};
    static const int T[12] = {0, 1, 2, 0, 2, 3, 0, 2, 1, 0, 3, 2};
    float sh = (lit(x, y, z) ? 0.96f : 0.55f) * (0.92f + (hsh(x, y, z) & 7) * 0.012f);
    int ox = (int)(hsh(x, 3, z) % 49) - 24, oz = (int)(hsh(x, 5, z) % 49) - 24;
    for (int q = 0; q < 2; q++) {
        if (m->nv + 4 > m->maxv || m->ni + 12 > m->maxi) return;
        int base = m->nv;
        for (int k = 0; k < 4; k++) {
            float u, v;
            tile_uv(TILE[b][1], (float)VU[k], (float)(1 - VY[k]), &u, &v);
            VC *p = &m->v[m->nv++];
            p->u = (unsigned short)(u * 32768.0f + 0.5f);
            p->v = (unsigned short)(v * 32768.0f + 0.5f);
            p->c = lum565(sh);
            p->x = (x & (CS - 1)) * 256 + P[q][k][0] + ox;
            p->y = (y & (CS - 1)) * 256 + VY[k] * 240;
            p->z = (z & (CS - 1)) * 256 + P[q][k][1] + oz;
        }
        for (int t = 0; t < 12; t++) m->ix[m->ni++] = base + T[t];
    }
}

/* ekinler: dikey dort duzlem ('#' bicimi) */
static void emit_crop(MB *m, int x, int y, int z, u8 b) {
    static const short P[4][2][2] = {
        {{16, 72}, {240, 72}}, {{240, 184}, {16, 184}}, {{72, 240}, {72, 16}}, {{184, 16}, {184, 240}}
    };
    static const int VY[4] = {0, 1, 1, 0}, VU[4] = {0, 0, 1, 1};
    static const int T[12] = {0, 1, 2, 0, 2, 3, 0, 2, 1, 0, 3, 2};
    float sh = (lit(x, y, z) ? 0.98f : 0.6f) * (0.92f + (hsh(x, y, z) & 7) * 0.012f);
    for (int q = 0; q < 4; q++) {
        if (m->nv + 4 > m->maxv || m->ni + 12 > m->maxi) return;
        int base = m->nv;
        for (int k = 0; k < 4; k++) {
            float u, v;
            tile_uv(TILE[b][1], (float)VU[k], (float)(1 - VY[k]), &u, &v);
            VC *p = &m->v[m->nv++];
            p->u = (unsigned short)(u * 32768.0f + 0.5f);
            p->v = (unsigned short)(v * 32768.0f + 0.5f);
            p->c = lum565(sh);
            p->x = (x & (CS - 1)) * 256 + P[q][VU[k]][0];
            p->y = (y & (CS - 1)) * 256 + VY[k] * 256;
            p->z = (z & (CS - 1)) * 256 + P[q][VU[k]][1];
        }
        for (int t = 0; t < 12; t++) m->ix[m->ni++] = base + T[t];
    }
}

/* hucre icinde kutu bicimli bloklar: sandik, kapi, sunak tasi */
static void emit_cbox(MB *m, int x, int y, int z, u8 b) {
    static const int T[6] = {0, 2, 1, 0, 3, 2};
    static const int CHF[4] = {1, 0, 5, 4}; /* sandigin on yuzu oyuncuya bakar */
    float q[6];
    block_box(b, q);
    int front = is_chest(b) ? CHF[b - CHEST] : -1;
    for (int f = 0; f < 6; f++) {
        int ax = f / 2;
        float edge = (f & 1) ? q[ax] : q[ax + 3];
        if (((f & 1) ? edge <= 0.0f : edge >= 1.0f) && opaque_b(gb(x + FN[f][0], y + FN[f][1], z + FN[f][2]))) continue;
        if (m->nv + 4 > m->maxv || m->ni + 6 > m->maxi) return;
        float sh = FSH[f] * (lit(x, y, z) ? 1.0f : 0.55f);
        int tile = f == front ? T_CHEST_F : TILE[b][f == 2 ? 0 : (f == 3 ? 2 : 1)];
        int base = m->nv;
        for (int k = 0; k < 4; k++) {
            float p3[3], t3[3], u, v;
            for (int i = 0; i < 3; i++) {
                p3[i] = FC[f][k][i] ? q[i + 3] : q[i];
                t3[i] = is_door(b) ? p3[i] : (float)FC[f][k][i]; /* kapi kirpilir, digerleri tum karoyu alir */
            }
            switch (f) {
            case 0: u = 1 - t3[2]; v = 1 - t3[1]; break;
            case 1: u = t3[2];     v = 1 - t3[1]; break;
            case 2: case 3: u = t3[0]; v = t3[2]; break;
            case 4: u = t3[0];     v = 1 - t3[1]; break;
            default: u = 1 - t3[0]; v = 1 - t3[1]; break;
            }
            tile_uv(tile, u, v, &u, &v);
            VC *p = &m->v[m->nv++];
            p->u = (unsigned short)(u * 32768.0f + 0.5f);
            p->v = (unsigned short)(v * 32768.0f + 0.5f);
            p->c = lum565(sh);
            p->x = (x & (CS - 1)) * 256 + (int)(p3[0] * 256);
            p->y = (y & (CS - 1)) * 256 + (int)(p3[1] * 256);
            p->z = (z & (CS - 1)) * 256 + (int)(p3[2] * 256);
        }
        for (int t = 0; t < 6; t++) m->ix[m->ni++] = base + T[t];
    }
}

/* merdiven: arka yari tam yukseklik, on yari yarim yukseklik (iki kutu); doku kutuya gore kirpilir */
static void emit_stair(MB *m, int x, int y, int z, u8 b) {
    static const int T[6] = {0, 2, 1, 0, 3, 2};
    static const int FRONT_F[4] = {1, 0, 5, 4}; /* arka kutunun on yuzu */
    static const int TOWARD_F[4] = {0, 1, 4, 5}; /* on kutunun arka kutuya bakan yuzu */
    int d = stair_dir(b);
    float qs[2][6];
    block_box(b, qs[0]); block_box2(b, qs[1]);
    for (int part = 0; part < 2; part++) {
        const float *q = qs[part];
        for (int f = 0; f < 6; f++) {
            int ax = f / 2;
            float edge = (f & 1) ? q[ax] : q[ax + 3];
            int onb = (f & 1) ? edge <= 0.0f : edge >= 1.0f;
            if (onb && opaque_b(gb(x + FN[f][0], y + FN[f][1], z + FN[f][2]))) continue;
            if (part == 1 && f == TOWARD_F[d]) continue; /* iki kutunun ic yuzu */
            int clip = (part == 0 && f == FRONT_F[d]); /* arka kutunun on yuzunun alt yarisi on kutuyla ortulu */
            if (m->nv + 4 > m->maxv || m->ni + 6 > m->maxi) return;
            float sh = FSH[f] * (lit(x, y, z) ? 1.0f : 0.55f);
            int tile = TILE[b][f == 2 ? 0 : (f == 3 ? 2 : 1)];
            int base = m->nv;
            for (int k = 0; k < 4; k++) {
                float p3[3], u, v;
                for (int i = 0; i < 3; i++) p3[i] = FC[f][k][i] ? q[i + 3] : q[i];
                if (clip && !FC[f][k][1]) p3[1] = 0.5f;
                switch (f) {
                case 0: u = 1 - p3[2]; v = 1 - p3[1]; break;
                case 1: u = p3[2];     v = 1 - p3[1]; break;
                case 2: case 3: u = p3[0]; v = p3[2]; break;
                case 4: u = p3[0];     v = 1 - p3[1]; break;
                default: u = 1 - p3[0]; v = 1 - p3[1]; break;
                }
                tile_uv(tile, u, v, &u, &v);
                VC *p = &m->v[m->nv++];
                p->u = (unsigned short)(u * 32768.0f + 0.5f);
                p->v = (unsigned short)(v * 32768.0f + 0.5f);
                p->c = lum565(sh);
                p->x = (x & (CS - 1)) * 256 + (int)(p3[0] * 256);
                p->y = (y & (CS - 1)) * 256 + (int)(p3[1] * 256);
                p->z = (z & (CS - 1)) * 256 + (int)(p3[2] * 256);
            }
            for (int t = 0; t < 6; t++) m->ix[m->ni++] = base + T[t];
        }
    }
}

/* yatak: yarim yukseklikte kutu; ust doku yastik bas ucuna gelecek sekilde dondurulur */
static void emit_bed(MB *m, int x, int y, int z, u8 b) {
    static const int T[6] = {0, 2, 1, 0, 3, 2};
    int dir = (b - BED) & 3, head = (b - BED) >= 4;
    int px_ = x + (head ? -BDX[dir] : BDX[dir]), pz_ = z + (head ? -BDZ[dir] : BDZ[dir]);
    for (int f = 0; f < 6; f++) {
        int nx = x + FN[f][0], ny = y + FN[f][1], nz = z + FN[f][2];
        if (f != 2) {
            if (nx == px_ && ny == y && nz == pz_ && is_bed(gb(nx, ny, nz))) continue; /* iki yarinin arasi */
            u8 nb = gb(nx, ny, nz);
            if (!is_bed(nb) && !vis(GRASS, nb)) continue;
        }
        if (m->nv + 4 > m->maxv || m->ni + 6 > m->maxi) return;
        float sh = FSH[f] * (lit(x, y, z) ? 1.0f : 0.55f);
        int base = m->nv;
        for (int k = 0; k < 4; k++) {
            const int *c = FC[f][k];
            float u, v;
            if (f == 2) {
                float cx = c[0] - 0.5f, cz = c[2] - 0.5f;
                float along = cx * BDX[dir] + cz * BDZ[dir] + 0.5f;
                float side = cx * -BDZ[dir] + cz * BDX[dir] + 0.5f;
                tile_uv(TILE[b][0], side, 1.0f - along, &u, &v);
            } else face_uvp(f, c, TILE[b][f == 3 ? 2 : 1], &u, &v);
            VC *p = &m->v[m->nv++];
            p->u = (unsigned short)(u * 32768.0f + 0.5f);
            p->v = (unsigned short)(v * 32768.0f + 0.5f);
            p->c = lum565(sh);
            p->x = ((x & (CS - 1)) + c[0]) * 256;
            p->y = (y & (CS - 1)) * 256 + c[1] * 144;
            p->z = ((z & (CS - 1)) + c[2]) * 256;
        }
        for (int t = 0; t < 6; t++) m->ix[m->ni++] = base + T[t];
    }
}

#define ALIGN16(n) (((n) + 15) & ~15)
/* 1 = basarili, 0 = bellek yok (eski mesh korunur) */
static int build_sec(int si) {
    static u8 mask[CS * CS * CS];
    Sec *s = &sec[si];
    int x0 = (si % NCX) * CS, z0 = ((si / NCX) % NCZ) * CS, y0 = (si / (NCX * NCZ)) * CS;
    MB op = { tmp_op, tmp_opi, 0, 0, MAXQ_OP * 4, MAXQ_OP * 6 };
    MB tr = { tmp_tr, tmp_tri, 0, 0, MAXQ_TR * 4, MAXQ_TR * 6 };
    int grp[9], plants = 0, custom = 0, i = 0;
    for (int y = y0; y < y0 + CS; y++)
        for (int z = z0; z < z0 + CS; z++)
            for (int x = x0; x < x0 + CS; x++, i++) {
                u8 b = world[IDX(x, y, z)];
                mask[i] = 0;
                if (!b || is_hidden(b)) continue;
                if (is_plant(b)) { plants = 1; continue; }
                if (is_custom(b)) { custom = 1; continue; }
                int trans = (is_water(b) || b == GLASS || b == FIRE || b == ZPORTAL);
                for (int f = 0; f < 6; f++) {
                    u8 nb = gb(x + FN[f][0], y + FN[f][1], z + FN[f][2]);
                    /* suyun yuzeyi blogun altinda kaldigi icin ustu kapali olsa da cizilir */
                    if (!vis(b, nb) && !(f == 2 && is_water(b) && !is_water(nb))) continue;
                    if (trans) emit_face(&tr, x, y, z, f, b, 1);
                    else mask[i] |= 1 << f;
                }
            }
    for (int f = 0; f < 6; f++) { /* opak yuzler yon yon gruplanir */
        grp[f] = op.ni; i = 0;
        for (int y = y0; y < y0 + CS; y++)
            for (int z = z0; z < z0 + CS; z++)
                for (int x = x0; x < x0 + CS; x++, i++)
                    if (mask[i] & (1 << f)) emit_face(&op, x, y, z, f, world[IDX(x, y, z)], 0);
    }
    grp[6] = op.ni;
    if (custom)
        for (int y = y0; y < y0 + CS; y++)
            for (int z = z0; z < z0 + CS; z++)
                for (int x = x0; x < x0 + CS; x++) {
                    u8 b = world[IDX(x, y, z)];
                    if (is_bed(b)) emit_bed(&op, x, y, z, b);
                    else if (is_stair(b)) emit_stair(&op, x, y, z, b);
                    else if (is_custom(b) && !is_plant(b)) emit_cbox(&op, x, y, z, b);
                }
    grp[7] = op.ni;
    if (plants)
        for (int y = y0; y < y0 + CS; y++)
            for (int z = z0; z < z0 + CS; z++)
                for (int x = x0; x < x0 + CS; x++) {
                    u8 b = world[IDX(x, y, z)];
                    if (is_crop(b)) emit_crop(&op, x, y, z, b);
                    else if (is_plant(b)) emit_plant(&op, x, y, z, b);
                }
    grp[8] = op.ni;

    int a = ALIGN16(op.nv * (int)sizeof(VC)), b = ALIGN16(op.ni * 2);
    int c = ALIGN16(tr.nv * (int)sizeof(VC)), d = ALIGN16(tr.ni * 2);
    int total = a + b + c + d;
    u8 *mem = NULL;
    if (total) {
        mem = (u8 *)memalign(16, total);
        if (!mem) return 0;
        memcpy(mem, op.v, op.nv * sizeof(VC));
        memcpy(mem + a, op.ix, op.ni * 2);
        memcpy(mem + a + b, tr.v, tr.nv * sizeof(VC));
        memcpy(mem + a + b + c, tr.ix, tr.ni * 2);
        sceKernelDcacheWritebackRange(mem, total);
    }
    free_sec(s);
    s->mem = mem; s->bytes = total; mesh_bytes += total;
    if (mem) {
        s->op = (VC *)mem; s->opi = (unsigned short *)(mem + a);
        s->tr = (VC *)(mem + a + b); s->tri = (unsigned short *)(mem + a + b + c);
    }
    memcpy(s->grp, grp, sizeof(grp)); s->ntr = tr.ni;
    s->built = 1; s->dirty = 0; s->urgent = 0;
    return 1;
}

/* bolum icindeki acik bosluklari tarayip yuzler arasi gorus baglantisini bulur */
static void calc_conn(int si) {
    static u8 done[CS * CS * CS];
    static unsigned short stk[CS * CS * CS];
    Sec *s = &sec[si];
    int x0 = (si % NCX) * CS, z0 = ((si / NCX) % NCZ) * CS, y0 = (si / (NCX * NCZ)) * CS;
    int i = 0;
    for (int y = 0; y < CS; y++)
        for (int z = 0; z < CS; z++)
            for (int x = 0; x < CS; x++, i++)
                done[i] = opaque_b(world[IDX(x0 + x, y0 + y, z0 + z)]);
    memset(s->conn, 0, sizeof(s->conn));
    for (int start = 0; start < CS * CS * CS; start++) {
        if (done[start]) continue;
        int sp = 0, faces = 0;
        stk[sp++] = start; done[start] = 1;
        while (sp) {
            int c = stk[--sp], x = c & 15, z = (c >> 4) & 15, y = c >> 8;
            if (x == 15) faces |= 1; else if (!done[c + 1]) { done[c + 1] = 1; stk[sp++] = c + 1; }
            if (x == 0) faces |= 2;  else if (!done[c - 1]) { done[c - 1] = 1; stk[sp++] = c - 1; }
            if (y == 15) faces |= 4; else if (!done[c + 256]) { done[c + 256] = 1; stk[sp++] = c + 256; }
            if (y == 0) faces |= 8;  else if (!done[c - 256]) { done[c - 256] = 1; stk[sp++] = c - 256; }
            if (z == 15) faces |= 16; else if (!done[c + 16]) { done[c + 16] = 1; stk[sp++] = c + 16; }
            if (z == 0) faces |= 32;  else if (!done[c - 16]) { done[c - 16] = 1; stk[sp++] = c - 16; }
        }
        for (int f = 0; f < 6; f++) if (faces & (1 << f)) s->conn[f] |= faces;
    }
    s->conn_dirty = 0;
}

/* ---------------- dunya uretimi ---------------- */
/* ---- yerlesim plani ----
 * Kara / su dagilimi dogal bir gurultu alanindan cikar: dunya kenarindaki denizler gurultuyle
 * burusur (koylar, yarimadalar, girintiler); icerde duzensiz sekilli goller ve yer yer kivrilan
 * nehirler olusur. Dairesel sekil yoktur. Ana karaya bagli olmayan kara parcalari (kopuk adalar)
 * suya cevrilir, cok kucuk gol cukurlari doldurulur.
 * Kiyi: egimli kumsal (genisligi kiyi boyunca degisir), cakil seritleri, yer yer dogrudan cimli
 * kiyi; sualtinda kiyidan acildikca yavasca derinlesen sig raf.
 * Kuzey kenar dag duvari (RIM_W); guneydogu kosede duzensiz bir col. */
#define LAY_SIDE 21.0f   /* yan denizlerin ortalama kiyi cizgisi (kenara uzaklik) */
#define LAY_SOUTH 18.0f  /* guney denizin ortalama kiyi cizgisi */
static u8 lay_water[WX * WZ], lay_zone[WX * WZ], lay_dw[WX * WZ], lay_dl[WX * WZ]; /* zone: 0 normal, 1 col */
static u8 lay_mark[WX * WZ];
static int lay_q[WX * WZ], lay_touch;
/* mesafe alani: 3-4 "chamfer" (gercek uzakliga yakin, kare degil yuvarlak konturlar); birim = 1/3 blok */
static void dist_field_m(const u8 *mask, u8 *d, int target) {
    for (int i = 0; i < WX * WZ; i++) d[i] = mask[i] == target ? 0 : 255;
    for (int z = 0; z < WZ; z++)
        for (int x = 0; x < WX; x++) {
            int i = x + WX * z, v = d[i];
            if (x > 0 && d[i - 1] + 3 < v) v = d[i - 1] + 3;
            if (z > 0) {
                if (d[i - WX] + 3 < v) v = d[i - WX] + 3;
                if (x > 0 && d[i - WX - 1] + 4 < v) v = d[i - WX - 1] + 4;
                if (x < WX - 1 && d[i - WX + 1] + 4 < v) v = d[i - WX + 1] + 4;
            }
            d[i] = v > 255 ? 255 : v;
        }
    for (int z = WZ - 1; z >= 0; z--)
        for (int x = WX - 1; x >= 0; x--) {
            int i = x + WX * z, v = d[i];
            if (x < WX - 1 && d[i + 1] + 3 < v) v = d[i + 1] + 3;
            if (z < WZ - 1) {
                if (d[i + WX] + 3 < v) v = d[i + WX] + 3;
                if (x < WX - 1 && d[i + WX + 1] + 4 < v) v = d[i + WX + 1] + 4;
                if (x > 0 && d[i + WX - 1] + 4 < v) v = d[i + WX - 1] + 4;
            }
            d[i] = v > 255 ? 255 : v;
        }
}
static void dist_field(u8 *d, int target) { dist_field_m(lay_water, d, target); }
#define DFLT(d) ((d) * (1.0f / 3.0f))
/* 4 komsulu tasma: ayni lay_water degerli bitisik hucreleri lay_mark yapar ve sayisini verir.
 * Hucreler lay_q[0..n-1] icinde kalir; lay_touch: harita kenarina (kuzey haric) deydi mi */
static int lay_fill(int start) {
    u8 v = lay_water[start];
    int hd = 0, tl = 0;
    lay_q[tl++] = start; lay_mark[start] = 1; lay_touch = 0;
    while (hd < tl) {
        int i = lay_q[hd++], x = i % WX, z = i / WX;
        if (x == 0 || x == WX - 1 || z == WZ - 1) lay_touch = 1;
        if (x > 0 && !lay_mark[i - 1] && lay_water[i - 1] == v) { lay_mark[i - 1] = 1; lay_q[tl++] = i - 1; }
        if (x < WX - 1 && !lay_mark[i + 1] && lay_water[i + 1] == v) { lay_mark[i + 1] = 1; lay_q[tl++] = i + 1; }
        if (z > 0 && !lay_mark[i - WX] && lay_water[i - WX] == v) { lay_mark[i - WX] = 1; lay_q[tl++] = i - WX; }
        if (z < WZ - 1 && !lay_mark[i + WX] && lay_water[i + WX] == v) { lay_mark[i + WX] = 1; lay_q[tl++] = i + WX; }
    }
    return tl;
}
/* alan buruklugu: koordinatlar genis olcekli gurultuyle oynatilir; sekiller dairesel / duz cikmaz */
static void lay_warp(int x, int z, float *wx, float *wz) {
    *wx = x + (fbm2(x * 0.035f + 11, z * 0.035f + 53) - 0.5f) * 44.0f;
    *wz = z + (fbm2(x * 0.035f + 97, z * 0.035f + 7) - 0.5f) * 44.0f;
}
/* kara / su maskesini uretir. Dondurdugu deger: ana karadan kopuk oldugu icin suya cevrilen kara orani (binde);
 * dunyanin ortasi kuzey dag seridine bagli degilse 1000 */
static int lay_build(int rivers, int lakes) {
    static u8 tmp[WX * WZ];
    for (int z = 0; z < WZ; z++)
        for (int x = 0; x < WX; x++) {
            int i = x + WX * z, water = 0;
            lay_zone[i] = 0;
            if (z < RIM_W) { lay_water[i] = 0; continue; } /* kuzey dag seridi her zaman kara */
            float wx, wz;
            lay_warp(x, z, &wx, &wz);
            int e = x < WX - 1 - x ? x : WX - 1 - x;
            float nt = clampf(1.0f - (z - RIM_W) / 36.0f, 0, 1); nt = nt * nt * (3 - 2 * nt); /* kuzey koselerde deniz uzaklasir */
            float a = e - LAY_SIDE + nt * 36.0f, b = (WZ - 1 - z) - LAY_SOUTH;
            float k = 14.0f, hh = fmaxf(k - fabsf(a - b), 0) / k; /* yumusak min: koseler yuvarlanir */
            float ed = fminf(a, b) - hh * hh * k * 0.25f;
            float fld = ed / 13.0f + (fbm2(wx * 0.028f + 31, wz * 0.028f + 77) - 0.5f) * 4.4f + (vn2(x * 0.085f + 5, z * 0.085f + 9) - 0.5f) * 0.8f;
            water = fld < 0 || e < 5 || WZ - 1 - z < 5; /* harita kenarinda her zaman bir miktar deniz */
            if (!water) {
                float cx = x - WX * 0.5f, cz = z - WZ * 0.5f;
                float nc = clampf((32.0f - sqrtf(cx * cx + cz * cz)) / 32.0f, 0, 1); /* dogma noktasi cevresi kuru kalir */
                float lk = fbm2(wx * 0.024f + 200, wz * 0.024f + 400) - nt * 0.25f - nc * 0.4f;
                if (lakes && lk > 0.645f) water = 1; /* duzensiz goller */
                if (rivers && nc < 0.4f && nt < 0.3f) { /* yer yer kopan, kivrilan akarsular */
                    float rv = fabsf(fbm2(wx * 0.017f + 500, wz * 0.017f + 500) - 0.5f);
                    float gt = fbm2(x * 0.02f + 700, z * 0.02f + 700);
                    if (gt > 0.5f && rv < 0.008f + (gt - 0.5f) * 0.12f) water = 1;
                }
            }
            lay_water[i] = water;
        }
    /* 3x3 cogunluk suzgeci: tek hucrelik cikinti / girintiler silinir, kiyi yumusar */
    for (int pass = 0; pass < 2; pass++) {
        memcpy(tmp, lay_water, sizeof(tmp));
        for (int z = RIM_W; z < WZ; z++)
            for (int x = 0; x < WX; x++) {
                int n = 0;
                for (int dz = -1; dz <= 1; dz++)
                    for (int dx = -1; dx <= 1; dx++) {
                        int xx = x + dx, zz = z + dz;
                        n += (xx < 0 || xx >= WX || zz >= WZ) ? 1 : tmp[xx + WX * zz];
                    }
                lay_water[x + WX * z] = n >= 5;
            }
    }
    /* ana kara: kuzey dag seridinden (her zaman kara) tasan parca; digerleri (kopuk adalar) suya doner.
     * Dunyanin ortasindaki kara bu parcaya bagli olmali, degilse maske kullanilamaz */
    memset(lay_mark, 0, sizeof(lay_mark));
    int center = -1;
    for (int r = 0; r < 100 && center < 0; r++)
        for (int dz = -r; dz <= r && center < 0; dz++)
            for (int dx = -r; dx <= r; dx++) {
                if (abs(dx) != r && abs(dz) != r) continue;
                int x = WX / 2 + dx, z = WZ / 2 + dz;
                if (x < 0 || x >= WX || z < 0 || z >= WZ) continue;
                if (!lay_water[x + WX * z]) { center = x + WX * z; break; }
            }
    lay_fill(0);
    if (center < 0 || !lay_mark[center]) return 1000;
    int total = 0, lost = 0;
    for (int i = 0; i < WX * WZ; i++)
        if (!lay_water[i]) { total++; if (!lay_mark[i]) { lay_water[i] = 1; lost++; } }
    /* denize baglanmayan kucuk su cukurlari ve kopuk dere parcalari doldurulur (gol en az 80 hucre) */
    for (int i = 0; i < WX * WZ; i++) {
        if (!lay_water[i] || lay_mark[i]) continue;
        int n = lay_fill(i);
        if (!lay_touch && n < 80) for (int q = 0; q < n; q++) lay_water[lay_q[q]] = 0;
    }
    /* guneydogu kosede duzensiz col */
    for (int z = RIM_W; z < WZ; z++)
        for (int x = 0; x < WX; x++) {
            int i = x + WX * z;
            if (lay_water[i]) continue;
            float wx, wz;
            lay_warp(x, z, &wx, &wz);
            float dx = (wx - 0.69f * WX) / (0.26f * WX), dz = (wz - 0.70f * WZ) / (0.26f * WZ);
            float dd = 1.0f - sqrtf(dx * dx + dz * dz) + (fbm2(wx * 0.03f + 900, wz * 0.03f + 900) - 0.5f) * 1.2f;
            if (dd > 0.50f) lay_zone[i] = 1;
        }
    return total ? lost * 1000 / total : 0;
}
static void make_layout(void) {
    /* ana kara cok kopuk cikarsa (ya da orta kuzey seride baglanmazsa) once akarsular, sonra goller kaldirilarak yeniden denenir */
    if (lay_build(1, 1) > 40 && lay_build(0, 1) > 40) lay_build(0, 0);
    dist_field(lay_dw, 1); /* karada: suya uzaklik */
    dist_field(lay_dl, 0); /* suda: karaya uzaklik */
}
/* (x,z) sutununun yuksekligi ve yuzey malzemesi: 0 cim / toprak, 1 kum, 2 cakil */
static void col_info(int x, int z, int *oh, int *osurf) {
    int i = x + WX * z, h, surf = 0;
    float n = fbm2(x * 0.02f, z * 0.02f), m = fbm2(x * 0.008f + 200, z * 0.008f + 200);
    float hn = 27 + (n - 0.5f) * 30 + fmaxf(0, m - 0.55f) * 90;
    if (hn < SEA + 3) hn = SEA + 3;
    if (lay_water[i]) {
        /* sig raf: kiyida tek blok derinlik, acildikca karekok egrisiyle derinlesir (acik denizde ~8 blok) */
        float dl = DFLT(lay_dl[i]);
        float depth = 1.0f;
        if (dl >= 1.5f) depth = 1.0f + 1.3f * sqrtf(dl - 1.0f) + (fbm2(x * 0.06f + 11, z * 0.06f + 5) - 0.5f) * 2.0f;
        if (depth < 1.0f) depth = 1.0f;
        if (depth > 9.0f) depth = 9.0f;
        h = SEA - (int)(depth + 0.5f);
        surf = (dl > 1.5f && vn2(x * 0.13f + 777, z * 0.13f + 777) > 0.76f) ? 2 : 1; /* kum tabanda cakil yamalari */
    } else {
        float dw = DFLT(lay_dw[i]);
        float k = clampf((dw - 1.0f) / 16.0f, 0, 1); k = k * k * (3 - 2 * k); /* kiyidan ice dogru yumusak yukselis */
        float base = SEA + 1;
        if (lay_zone[i] == 1) hn = SEA + 2 + (hn - SEA - 2) * 0.35f;
        h = (int)(base + (hn - base) * k + 0.5f);
        /* kumsal genisligi kiyi boyunca degisir: bazen genis kumsal, bazen dogrudan cimli kiyi */
        float bw = (fbm2(x * 0.04f + 400, z * 0.04f + 400) - 0.43f) * 36.0f + (vn2(x * 0.2f + 40, z * 0.2f + 60) - 0.5f) * 2.5f;
        if (lay_zone[i] == 1 || dw <= bw) surf = 1;
        if (dw <= 2.3f && vn2(x * 0.15f + 31, z * 0.15f + 53) > 0.78f) surf = 2; /* su kenarinda cakil seritleri */
        if (surf && dw < 2.4f) h = SEA; /* kumsalin su kenari seridi deniz seviyesinde: suya yumusak giris, dik basamak yok */
    }
    if (h < 3) h = 3;
    if (h > 56) h = 56;
    *oh = h; *osurf = surf;
}
/* magara gurultusu kafes degerleri (hf) onbellegi: vn3 ile birebir ayni sonuc, ama sekiz karma yerine tablo okunur */
static float cave_t[2][16 * 9 * 16];
static void cave_tab_init(void) {
    static const int O[2][3] = {{0, 0, 0}, {43, 17, 91}};
    for (int f = 0; f < 2; f++)
        for (int iz = 0; iz < 16; iz++)
            for (int iy = 0; iy < 9; iy++)
                for (int ix = 0; ix < 16; ix++) cave_t[f][(iz * 9 + iy) * 16 + ix] = hf(O[f][0] + ix, O[f][1] + iy, O[f][2] + iz);
}
static float vn3t(const float *t, int ox, int oy, int oz, float x, float y, float z) {
    int ix = (int)floorf(x), iy = (int)floorf(y), iz = (int)floorf(z);
    int a = ix - ox, b = iy - oy, c = iz - oz;
    if (a < 0 || a > 14 || b < 0 || b > 7 || c < 0 || c > 14) return vn3(x, y, z); /* tablo disi: dogrudan hesapla */
    float fx = sm(x - ix), fy = sm(y - iy), fz = sm(z - iz);
    const float *p = t + (c * 9 + b) * 16 + a;
    float c00 = lerp(p[0], p[1], fx), c10 = lerp(p[16], p[17], fx);
    float c01 = lerp(p[144], p[145], fx), c11 = lerp(p[160], p[161], fx);
    return lerp(lerp(c00, c10, fy), lerp(c01, c11, fy), fz);
}
static void gen_world(u32 sd) {
    seed = sd; rngs = sd ^ 0x9E3779B9u;
    memset(world, 0, NW);
    cave_tab_init();
    make_layout();
    for (int z = 0; z < WZ; z++)
        for (int x = 0; x < WX; x++) {
            int h, surf;
            col_info(x, z, &h, &surf);
            hmap[x + WX * z] = h;
            for (int y = 0; y <= h; y++) {
                u8 b;
                if (y == 0) b = BEDROCK;
                else if (y < h - 3) {
                    b = STONE;
                    if (y > 3 && y < h - 1) {
                        float c1 = vn3t(cave_t[0], 0, 0, 0, x * 0.07f, y * 0.1f, z * 0.07f);
                        if (fabsf(c1 - 0.5f) < 0.055f) { /* ikinci gurultu yalnizca ilki uygunsa hesaplanir */
                            float c2 = vn3t(cave_t[1], 43, 17, 91, x * 0.07f + 43, y * 0.1f + 17, z * 0.07f + 91);
                            if (fabsf(c2 - 0.5f) < 0.055f) b = AIR;
                        }
                    }
                    if (b == AIR && y <= 9) b = LAVA; /* derin magara tabanlarinda lav golleri */
                    if (b == STONE) {
                        u32 r = rnd() % 1000;
                        if (r < 14) b = COAL;
                        else if (r < 22 && y < 36) b = IRON;
                        else if (r < 26 && y < 20) b = GOLD;
                        else if (r < 28 && y < 13) b = DIAMOND;
                        else if (r < 34 && y < 18) b = OBSID; /* derin tasta obsidyen */
                        else if (r < 40) b = GRAVEL;
                    }
                } else if (y < h) b = surf == 1 ? SAND : (surf == 2 ? GRAVEL : DIRT);
                else {
                    if (surf == 1) b = SAND;
                    else if (surf == 2) b = GRAVEL;
                    else if (h > 44) b = SNOW;
                    else b = GRASS;
                }
                world[IDX(x, y, z)] = b;
            }
            for (int y = h + 1; y <= SEA; y++) world[IDX(x, y, z)] = WATER;
        }
    /* lav gollerinin kenarinda obsidyen kabuk */
    for (int z = 1; z < WZ - 1; z++)
        for (int x = 1; x < WX - 1; x++)
            for (int y = 4; y <= 10; y++) {
                if (world[IDX(x, y, z)] != LAVA) continue;
                for (int d = 0; d < 6; d++) {
                    int nx = x + FN[d][0], ny = y + FN[d][1], nz = z + FN[d][2];
                    if (world[IDX(nx, ny, nz)] == STONE && hsh(nx, ny, nz) % 100 < 35) world[IDX(nx, ny, nz)] = OBSID;
                }
            }
    /* obsidyen kumeleri: kolay bulunsun diye derin tasin icinde kucuk damarlar */
    for (int v = 0; v < 170; v++) {
        int x = 6 + (int)(rnd() % (WX - 12)), z = 6 + (int)(rnd() % (WZ - 12)), y = 5 + (int)(rnd() % 13);
        for (int k = 0; k < 7; k++) {
            if (world[IDX(x, y, z)] == STONE) world[IDX(x, y, z)] = OBSID;
            x += (int)(rnd() % 3) - 1; y += (int)(rnd() % 3) - 1; z += (int)(rnd() % 3) - 1;
            if (x < 2 || x >= WX - 2 || z < 2 || z >= WZ - 2 || y < 3 || y > 20) break;
        }
    }
    /* agaclar */
    for (int z = 3; z < WZ - 3; z++)
        for (int x = 3; x < WX - 3; x++) {
            int h = hmap[x + WX * z];
            if (world[IDX(x, h, z)] != GRASS || rnd() % 90 != 0) continue;
            int th = 4 + rnd() % 3;
            if (h + th + 2 >= WY) continue;
            for (int dy = th - 2; dy <= th + 1; dy++) {
                int r = dy >= th ? 1 : 2;
                for (int dz = -r; dz <= r; dz++)
                    for (int dx = -r; dx <= r; dx++) {
                        if (r == 2 && abs(dx) == 2 && abs(dz) == 2 && (rnd() & 1)) continue;
                        if (world[IDX(x + dx, h + dy, z + dz)] == AIR) world[IDX(x + dx, h + dy, z + dz)] = LEAVES;
                    }
            }
            for (int dy = 1; dy <= th; dy++) world[IDX(x, h + dy, z)] = LOG;
        }
    /* cim, cicek, kaktus */
    for (int z = 1; z < WZ - 1; z++)
        for (int x = 1; x < WX - 1; x++) {
            int h = hmap[x + WX * z];
            if (h >= WY - 5 || world[IDX(x, h + 1, z)] != AIR) continue;
            u8 g = world[IDX(x, h, z)];
            if (g == GRASS) {
                u32 q = rnd() % 100;
                float patch = vn2(x * 0.11f + 500, z * 0.11f + 500);
                if (q < (patch > 0.6f ? 30u : 3u)) world[IDX(x, h + 1, z)] = TALLGRASS;
                else if (q >= 98) world[IDX(x, h + 1, z)] = (vn2(x * 0.05f, z * 0.05f) > 0.5f) ? ROSE : DANDY;
            } else if (g == SAND && h > SEA + 1 && lay_zone[x + WX * z] == 1 && rnd() % 60 == 0) {
                int th = 1 + rnd() % 3;
                for (int dy = 1; dy <= th; dy++) world[IDX(x, h + dy, z)] = CACTUS;
            }
        }
    for (int z = 0; z < WZ; z++) for (int x = 0; x < WX; x++) update_top(x, z);
}

/* ---------------- oyun durumu ---------------- */
typedef struct { float x, y, z, vx, vy, vz; int ground; float impact; } Ent;
typedef struct { u8 id, n; u16 d; } Slot; /* d = asinma (dayaniklilik) */
typedef struct { int alive, type; Ent e; float yaw, hp, hurt, timer, dx, dz, atk, anim, panic, shorn, voice, stepT;
    float stun, slow, windup, memory, lx, lz, losT, hx, hz; int los, home; } Mob; /* slow: kemik kilicinin yavaslatmasi (sn) */ /* hx,hz,home: koylunun evi */ /* sersemleme, saldiri hazirligi, hafiza, son gorulen yer */
enum { MOB_PIG, MOB_ZOMBIE, MOB_SHEERHA, MOB_SHEEP, MOB_VILLAGER, MOB_GOAT };
typedef struct { int alive; u8 id, n; u16 d; Ent e; float age, delay; } Item;
#define MAXMOB 18
#define MAXITEM 96
enum { ST_PLAY, ST_MENU, ST_INV, ST_DEAD, ST_HELP, ST_TITLE, ST_CRAFT, ST_SLEEP, ST_CHEST, ST_END }; /* ST_END: Kara Seytan oldun, oyun bitti */
typedef struct { u8 used, dim; short x, y, z; Slot s[27]; } Chest;
#define MAXCHEST 96
/* magara kapisi: (x,y,z) = kapi aciklginin orta alt hucresi; state 0 kapali, 1 aciliyor, 2 acik */
typedef struct { int on, x, y, z, state; float t; } Gate;
typedef struct { int on, x, y, z; } Ruin;
static Chest chests[MAXCHEST];
static Gate cave;
static Ruin ruin;
static int open_ch = -1, chest_cur, portal_latch, told_cave, told_ruin;
static float portal_t, fade_in;

static Ent pl;
static float yaw, pitch, hp = 20, airt = 10, inv_t, atkcd, brkcd, placecd, brk_p, nameT, gt, lastStart = -9, spawnT = 3;
static int mode, flying, sprint, hot, state = ST_PLAY, headW, headL;
static float lavaT;
static int brk_x = -1, brk_y, brk_z;
static Slot inv[36];
static Mob mobs[MAXMOB];
static Item items[MAXITEM];
static float dayT = 0.2f, dayf = 1;
static int timeMode, rdist = 5, lookSens = 3;
static float spawnx, spawny, spawnz;
static char msg[64];
static float msgT;
static int menuSel, invTab, invCur, invHeld = -1, palCur, palScroll, recCur; /* palScroll: yaratici paletinde ilk gorunen satir */
static float food = 20, sat = 5, exh, starveT, eatT, swingP, equipT, bobT, handSpd, fovAdd, eyeH = 1.62f;
/* ---- KILIC KOMBOSU: 1 normal, 2 hizli, 3 yavas + fazla hasar ---- */
static int cmb_step, cmb_hit, cmb_queue;      /* cmb_step: 0..2 */
static float cmb_t = -1, cmb_win, cmb_rest;   /* cmb_t: -1 bos, 0..1 vurus ilerlemesi */
static const float CMB_DUR[3] = {0.38f, 0.27f, 0.62f}; /* saniye */
static const float CMB_IMP[3] = {0.52f, 0.52f, 0.71f}; /* hasarin islendigi an */
static const float CMB_MUL[3] = {1.0f, 1.0f, 2.0f};    /* hasar carpani */

/* ---- KILIC EL ANIMASYONU (3 boyutlu model) ----
 * Poz: tutus noktasi (x, y: ekran pikseli), a: bicagin dikeyden SAGA egimi (rad), s: olcek,
 *      yw: kilicin dikey eksen etrafinda donusu (yan kalinlik gorunsun diye), pt: one (-) / arkaya (+) yatma.
 * 1. vurus: sagdan sola   2. vurus: soldan saga   3. vurus: sag ustten sol alta capraz, bicagin keskin SOL kenariyla (agir). */
typedef struct { float x, y, a, s, yw, pt; } SPose;
#define SW_K 0.035f     /* model birimi (piksel) -> dunya olcegi */
static SPose sp_lerp(SPose a, SPose b, float k) {
    SPose r = { lerp(a.x, b.x, k), lerp(a.y, b.y, k), lerp(a.a, b.a, k), lerp(a.s, b.s, k), lerp(a.yw, b.yw, k), lerp(a.pt, b.pt, k) };
    return r;
}
/*                           x    y   egim   olcek   don    yatma */
static const SPose SP_REST = { SCR_W - 100, SCR_H - 14, 0.28f, 1.00f, -0.55f, 0.00f };
static const SPose SP_W[3] = { { 385, 246,  0.95f, 1.00f, -0.90f,  0.00f },   /* 1: saga cekilmis                      */
                               { 245, 236, -1.10f, 1.00f, -0.15f, -0.45f },   /* 2: solda hazir                        */
                               { 350, 172,  0.85f, 1.00f, -0.55f,  0.10f } }; /* 3: sag ustte kaldirilmis              */
static const SPose SP_E[3] = { { 250, 228, -1.25f, 1.00f, -0.15f, -0.45f },   /* 1: solda bitti                        */
                               { 370, 244,  0.95f, 1.00f, -0.85f, -0.15f },   /* 2: sagda bitti                        */
                               { 258, 238, -1.25f, 0.98f, -0.20f, -0.30f } }; /* 3: sol altta bitti (sol kenarla)      */
static const float SP_TW[3] = {0.26f, 0.26f, 0.48f};  /* hazirlik biter */
static const float SP_TE[3] = {0.60f, 0.60f, 0.78f};  /* savurma biter  */
static SPose shp = { SCR_W - 100, SCR_H - 14, 0.28f, 1.00f, -0.55f, 0.00f }, cmb_from = { SCR_W - 100, SCR_H - 14, 0.28f, 1.00f, -0.55f, 0.00f };
static SPose trl[12]; static float trl_age[12]; static int trl_n, trl_heavy; /* savurma izi: uc gecmisi */
/* poz -> dunya donusumu (merkezi islemci yapar; GU matrisi birim kalir). Sira: egim (Z), yatma (X), don (Y) */
typedef struct { float cA, sA, cP, sP, cY, sY, k, tx, ty, tz; } SwX;
static void sw_setx(SwX *t, SPose p) {
    t->cA = cosf(p.a);  t->sA = sinf(p.a);
    t->cP = cosf(p.pt); t->sP = sinf(p.pt);
    t->cY = cosf(p.yw); t->sY = sinf(p.yw);
    t->k = SW_K * p.s;
    t->tx = (p.x - SCR_W * 0.5f) / (SCR_W * 0.5f) * 1.0264f; /* 60 derece dikey gorus, 16:9, derinlik 1 */
    t->ty = -(p.y - SCR_H * 0.5f) / (SCR_H * 0.5f) * 0.5774f;
    t->tz = -1.0f;
}
static void sw_apply(const SwX *t, float x, float y, float z, float *o) {
    float x1 = x * t->cA + y * t->sA, y1 = -x * t->sA + y * t->cA;
    float y2 = y1 * t->cP - z * t->sP, z2 = y1 * t->sP + z * t->cP;
    float x3 = x1 * t->cY + z2 * t->sY, z3 = -x1 * t->sY + z2 * t->cY;
    o[0] = x3 * t->k + t->tx; o[1] = y2 * t->k + t->ty; o[2] = z3 * t->k + t->tz;
}
/* kilicin ekseni uzerindeki bir noktanin (ly: kabzadan piksel birimi) ekran konumu */
static int sw_proj(SPose p, float ly, float *sx, float *sy) {
    SwX t; float o[3];
    sw_setx(&t, p); sw_apply(&t, 0, ly, 0, o);
    if (o[2] > -0.15f) return 0;
    *sx = SCR_W * 0.5f * (1 + o[0] / (-o[2]) / 1.0264f);
    *sy = SCR_H * 0.5f * (1 - o[1] / (-o[2]) / 0.5774f);
    return 1;
}
static void sword_pose_step(float dt) {
    int s = cmb_step;
    for (int i = 0; i < trl_n; i++) trl_age[i] += dt;
    while (trl_n > 0 && trl_age[0] > 0.18f) {
        for (int i = 1; i < trl_n; i++) { trl[i - 1] = trl[i]; trl_age[i - 1] = trl_age[i]; }
        trl_n--;
    }
    if (cmb_t >= 0) {
        float t = cmb_t, tw = SP_TW[s], te = SP_TE[s];
        if (t < tw) shp = sp_lerp(cmb_from, SP_W[s], sm(t / tw));                  /* hazirlik: yumusak */
        else if (t < te) { float k = (t - tw) / (te - tw); shp = sp_lerp(SP_W[s], SP_E[s], k * k); } /* savurma: hizlanarak */
        else shp = sp_lerp(SP_E[s], sp_lerp(SP_E[s], SP_REST, 0.35f), sm(clampf((t - te) / (1 - te), 0, 1))); /* vurustan sonra az gevser */
        if (t >= tw && t < te + 0.10f) {
            if (trl_n == 12) { for (int i = 1; i < 12; i++) { trl[i - 1] = trl[i]; trl_age[i - 1] = trl_age[i]; } trl_n--; }
            trl[trl_n] = shp; trl_age[trl_n] = 0; trl_n++; trl_heavy = (s == 2);
        }
    } else {
        SPose tg = SP_REST;
        if (swingP > 0) { /* blok kirarken / etkilesirken kisa kesme hareketi */
            float sw = sinf(swingP * PI);
            tg.x -= 34 * sw; tg.y += 8 * sw; tg.a -= 0.75f * sw; tg.s -= 0.06f * sw; tg.pt -= 0.55f * sw;
        }
        shp = sp_lerp(shp, tg, clampf(dt * (cmb_win > 0 ? 5.0f : 9.0f), 0, 1)); /* kombo araligi: yavasca geri doner */
    }
}
static int sneak, sneak_on, titSel, titMsg, lastHot = -1;
static u8 lastHotId;
static u16 add_d, spawn_d;
static int autoJump = 1, showInfo, drawnSecs, npal;
static u8 pal[NB];
static float drownT, cactusT, sleepT, eatSndT;
static int bedSet, bedX, bedY, bedZ, craftSt, useLock, wasInWater, stepN;
static float wspawnx, wspawny, wspawnz; /* dunyanin dogma noktasi (yatak yoksa) */
static const char *hint, *mobTag; /* mobTag: nisan alinan mobun adi */
static int fwdHeld;
static float fwdTap = -9;

/* ---- KARA SHEERHA (karanlik dunya boss'u): durum ve onceden bildirimler ---- */
#define BOSS_HP 260.0f
#define BOSS_R 1.75f      /* govde yatay yaricapi */
#define ARENA_R 20        /* arena zemini yaricapi */
#define ALERT_R 34.0f     /* uyurken sesin duyuldugu mesafe */
enum { BS_SLEEP, BS_WAKE, BS_HUNT, BS_BLINK, BS_STARE, BS_LEAVE, BS_SETTLE, BS_ROAR, BS_FIGHT, BS_DEAD };
enum { BA_NONE, BA_LASER, BA_REV, BA_RUSH, BA_REST };
typedef struct {
    int on, dead, state, atk, phase2, sub, hitDone, moved, told, sleepy, combo, last, beamHit, beamOn;
    int cx, cy, cz;                 /* arena merkezi (blok) ve ayakta durulan seviye */
    float x, y, z, yaw, hp, t, at, rise, rear, alert, heard, quiet, cool, hurt, light, shk, shake;
    float sx, sz, tx, tz, wander, wheel, stepT, snore, burnT, aimP, beamLen, dirx, dirz;
    float rushLeft, rushTot, restLen, bump, vuln, lsnd, openM, far;
    float ltx, lty, ltz;            /* lazerin gecikmeli takip ettigi hedef nokta */
} Boss;
static Boss boss;
static void boss_noise(float amt);
static int boss_ray(float reach, float *dist);
static void boss_hit(float dmg);
static void boss_blast(int cx, int cy, int cz);

/* ---- FINAL: portala cekirdek atma, dunyanin yikilisi, VOID boyutu ve KARA SEYTAN ---- */
#define VOID_X (WX / 2)
#define VOID_Z (WZ / 2)
#define VOID_Y 30          /* orta adanin yuzey seviyesi */
typedef struct {
    int stage;             /* 0 yok, 1 portal bozuk, 2 dunya cokuyor */
    int softland;          /* void'e dusus: yavas dusus (inince agir carpma efekti) */
    int told;              /* "kacacak yer kalmadi" uyarisi verildi mi */
    float t, cd, glitch, flash, shake, ringR, rumbleT;
    float rmax;            /* yikilis yaricapi: en uzak kenardan baslar, merkeze kuculur */
    float fallT;           /* yikilista dibe dustukten sonra gecen sure (0 = henuz dusmedi) */
} Fin;
#define DEVIL_HP 240.0f
typedef struct {
    int on, atk, hand, started, told, rr, dead, phase2, hhand;
    float t, rise, x, y, z, yaw, roar, cool, at, ax, az, gy, tcool;
    float hp, hurt, deadT, hitSnd;
    float h[2][3];         /* iki elin dunya konumu */
    /* kafa saldirisi: x,y,z kafanin ESKI YERI, hx,hy,hz kafanin o anki konumu */
    int hs, hroar;         /* HS_* durumu; hroar: sersemledikten sonra donunce bagiracak */
    float hx, hy, hz, hyaw, ht, hcool, boost;
    float tx, ty, tz;      /* isirmak icin kafa merkezinin hedefi */
    float sx, sy, sz;      /* vuruldugu andaki konum (sarsinti animasyonu) */
    int gp;                /* agizdayken yapilan vurus sayisi */
    float gtm, gd, wave, fsp, hvx, hvy, hvz; /* gtm: agizda gecen sure, gd: sindirim sayaci, wave: sok dalgasi, fsp: ucus hizi, hv*: kafa hizi */
} Devil;
enum { HS_IDLE, HS_CHARGE, HS_FLY, HS_STUN, HS_BACK, HS_ROAR, HS_GRAB };
#define HEAD_CHARGE_T 1.7f   /* sarj suresi */
#define HEAD_STUN_T 2.0f     /* sersemleme: vurma firsati (kisaltildi) */
#define HEAD_ROAR_T 1.8f
#define HEAD_BOOST_T 6.0f    /* kukremeden sonraki kisa hizlanma */
#define HEAD_BOOST_K 1.18f
#define HEAD_REACH 16.0f     /* kafa cok buyuk: normalden uzaktan vurulur */
#define HEAD_FRONT 10.0f     /* kafanin on yuzu (vurus kutusu) */
#define HEAD_DROP 7.0f       /* agiz boslugu, kafa merkezinin (goz hizasi) bu kadar altinda */
#define MOUTH_Z 5.0f         /* yakalaninca oyuncunun gozu agzin icinde, kafa merkezinin bu kadar onunde */
#define GRAB_NEED 6          /* agizdan kurtulmak icin gereken vurus sayisi */
#define GRAB_DIGEST_T 16.0f  /* gorsel sindirim olcegi (sn) */
static Fin fin;
static Devil dev;
static int void_done;      /* dunya bir kez yikildi: karanlik dunya artik yok */
static int can_fly;        /* Kara Seytan yenilince kazanilan ucma gucu (hayatta kalmada da ucar) */
static int devil_beaten;   /* Kara Seytan yenildi: Seytan bir daha gelmez (VOID'de asagi atlarsan yeryuzune donersin) */
static float void_t;
/* ---- EON: Kara Seytan'dan sonra yillar akar, DUNYA CEKIRDEGI curur, isin seni Kara Seytan yapar (oyun biter) ---- */
#define EON_WAIT_T 20.0f   /* cekirdek cebindeyken bu kadar sn beklersen zaman hizlanir */
#define EON_WARP_T 26.0f   /* 10000 yil bu surede akar */
#define EON_ROT_T 16.0f    /* cekirdegin curumesi */
#define EON_CHARGE_T 3.0f  /* kuruyan cekirdegin isin icin sarj suresi */
#define EON_BEAM_T 1.6f    /* isin cikis suresi: sonunda carpar ve donusursun */
#define EON_YEARS 10000.0f
/* phase: 0 bekleme, 1 yillar akar (adalar donusur), 2 cekirdek curur, 3 isin sarji, 4 isin */
typedef struct { int phase; float wait, t, year, rot, fx, fy, fz, cx, cy, cz, cd; } Eon;
static Eon eon;
static float end_t;        /* oyun sonu ekraninin sayaci */
#define CRACK_N 18          /* ekrani kirmak icin gereken X sayisi */
static int crackN, dmode;   /* dmode: 1 = Kara Seytan gucleri, 0 = envanter */
static float shatterT = -1, crackShk, dpCdR, dpCdL;
static float dhT = -1, dhX, dhY, dhZ, dhVX, dhVY, dhVZ, dhYaw; static u32 dhHit;   /* firlatilan el */
static float dashChg, dashT, dashVX, dashVZ, biteT;  /* d-pad sag: sarjli atilma + yutma */
static float dashVY, mouthT = -1; static int dashAir, dashLock, mouthType;        /* agizda tutulan canli */
static float dsT = -1, dsX, dsY, dsZ;                                              /* yere vuran el */
static int devil_form;     /* isin carpti: Kara Seytan oldun (oyun biter) */
static void finale_core(void);
static int void_death;     /* VOID'de dibe dusup OLDUN (yaratici modda da): yeniden dogunca yeryuzune donersin */
#define GOLD_T 4.2f        /* portalin sararip aydinlik dunyanin dogmasina kadar gecen sure */
static int gold_on;        /* DUNYA CEKIRDEGI karanlik dunya portalina atildi: portal sararir, sonra aydinlik dunya dogar */
static float gold_t;
#define GOLD_POP_T 1.6f   /* portal patladiktan sonra efektin suresi */
static float gold_pop;    /* > 0: portal patlama efekti suruyor */
static void devil_start(int resumed);
static void devil_hit(int h, float dmg);
static int devil_ray(float reach, float *dist, int *which);

static void say(const char *s) { (void)s; } /* sari ekran yazilari kaldirildi */
static void sayw(const char *s) { strncpy(msg, s, 63); msg[63] = 0; msgT = 2.5f; } /* yalnizca dunyalara girerken yazilir */

/* ---- envanter ---- */
static int maxs(u8 id) { return ((id >= TOOL0 && id <= TOOL_LAST) || id == FSTEEL || id == SHEARS || is_bed(id) || id == HOE || id == BUCKET || id == WBUCKET || id == BOW || id == SPINNER || id == BONESWORD) ? 1 : 64; }
static int add_item(u8 id, int n) {
    int mx = maxs(id);
    for (int i = 0; i < 36 && n > 0; i++)
        if (inv[i].id == id && inv[i].n < mx) { int t = mx - inv[i].n; if (t > n) t = n; inv[i].n += t; n -= t; }
    for (int i = 0; i < 36 && n > 0; i++)
        if (!inv[i].id) { int t = n > mx ? mx : n; inv[i].id = id; inv[i].n = t; inv[i].d = add_d; n -= t; }
    add_d = 0;
    return n;
}
static int count_item(u8 id) { int c = 0; for (int i = 0; i < 36; i++) if (inv[i].id == id) c += inv[i].n; return c; }
static void remove_item(u8 id, int n) {
    for (int i = 35; i >= 0 && n > 0; i--)
        if (inv[i].id == id) { int t = inv[i].n < n ? inv[i].n : n; inv[i].n -= t; n -= t; if (!inv[i].n) inv[i].id = 0; }
}
static int vis_slot_order(int c) { return c < 27 ? 9 + c : c - 27; }
static void starter_kit(void) {
    static const u8 k[9] = {GRASS, DIRT, STONE, COBBLE, PLANKS, LOG, SAND, GLASS, TNT};
    memset(inv, 0, sizeof(inv));
    for (int i = 0; i < 9; i++) { inv[i].id = k[i]; inv[i].n = 64; }
}
/* st: 0 = her yerde, 1 = calisma masasi yakininda, 2 = ocak yakininda */
typedef struct { u8 a, an, b, bn, out, on, st, c, cn, d, dn; } Rec; /* c / d: 3. ve 4. malzeme (yoksa 0) */
static const Rec REC[] = {
    {LOG,1,0,0,PLANKS,4,0}, {PLANKS,2,0,0,STICK,4,0}, {PLANKS,4,0,0,WORKBENCH,1,0},
    {INGOT_I,1,FLINT,1,FSTEEL,1,0}, {COBBLE,8,0,0,FURNACE,1,1},
    {WOOL,3,PLANKS,3,BED,1,1}, {INGOT_I,2,0,0,SHEARS,1,1},
    {IRON,1,COAL,1,INGOT_I,1,2}, {GOLD,1,COAL,1,INGOT_G,1,2}, {PORK,1,COAL,1,COOKED,1,2},
    {SAND,1,COAL,1,GLASS,1,2}, {COBBLE,1,COAL,1,STONE,1,2}, {PLANKS,3,STICK,2,TOOL0+0,1,1}, {COBBLE,3,STICK,2,TOOL0+1,1,1}, {INGOT_I,3,STICK,2,TOOL0+2,1,1}, {DIAMOND,3,STICK,2,TOOL0+3,1,1},
    {PLANKS,3,STICK,2,TOOL0+4,1,1}, {COBBLE,3,STICK,2,TOOL0+5,1,1}, {INGOT_I,3,STICK,2,TOOL0+6,1,1}, {DIAMOND,3,STICK,2,TOOL0+7,1,1},
    {PLANKS,1,STICK,2,TOOL0+8,1,1}, {COBBLE,1,STICK,2,TOOL0+9,1,1}, {INGOT_I,1,STICK,2,TOOL0+10,1,1}, {DIAMOND,1,STICK,2,TOOL0+11,1,1},
    {PLANKS,2,STICK,1,TOOL0+12,1,1}, {COBBLE,2,STICK,1,TOOL0+13,1,1}, {INGOT_I,2,STICK,1,TOOL0+14,1,1}, {DIAMOND,2,STICK,1,TOOL0+15,1,1},
    {STONE,4,0,0,BRICK,4,1}, {PLANKS,6,0,0,BOOKS,1,1}, {POWDER,3,SAND,2,TNT,1,1},
    {INGOT_G,1,COAL,1,GLOW,2,1}, {GRAVEL,2,0,0,COBBLE,2,0},
    {SAND,4,0,0,SANDSTONE,4,0}, {STONE,2,COBBLE,2,SBRICK,4,1},
    {PLANKS,8,0,0,CHEST,1,1}, {PLANKS,6,0,0,DOOR,1,1}, {PLANKS,6,0,0,STAIRW,4,1}, {COBBLE,6,0,0,STAIRC,4,1}, {PLANKS,2,STICK,2,HOE,1,1}, {WHEATI,3,0,0,BREAD,1,0},
    {INGOT_I,3,0,0,BUCKET,1,1}, {INGOT_G,4,0,0,GOLDB,1,1},
    {DIAMOND,4,OBSID,6,KEYCORE,1,1},
    {WOOL,1,POWDER,1,FBOOK,1,1, PORK,2, KEYCORE,1} /* sac uzatma kitabi: yun + barut + 2 et + anahtar cekirdegi */
    ,{CACTUS,3,SAND,8,DCORE,1,1, KEYCORE,1} /* col cekirdegi: kaktus + kum + anahtar cekirdegi */
    ,{STICK,3,WOOL,2,BOW,1,1}, {STICK,1,COBBLE,1,ARROW,4,1}, {ARROW,8,REQIEM,1,REQARROW,8,1}, {INGOT_I,4,STICK,1,SPINNER,1,1}
    ,{DSTONE,2,STICK,1,BONESWORD,1,1} /* kemik kilici: 2 dinozor tas agi + 1 cubuk */
};
#define NREC ((int)(sizeof(REC) / sizeof(REC[0])))
static int near_block(u8 blk, int rad) {
    int cx = (int)floorf(pl.x), cy = (int)floorf(pl.y + 1), cz = (int)floorf(pl.z);
    for (int y = cy - rad; y <= cy + rad; y++) for (int z = cz - rad; z <= cz + rad; z++) for (int x = cx - rad; x <= cx + rad; x++)
        if (gb(x, y, z) == blk) return 1;
    return 0;
}
static int st_ok(int st) { return st == 0 || (st == 1 && near_block(WORKBENCH, 4)) || (st == 2 && near_block(FURNACE, 4)); }

static void craft(const Rec *r, int station) {
    if (mode == 1) { /* hayatta kalma: istasyon ve malzeme gerekir; yaraticida bedava */
        if (r->st != station && !st_ok(r->st)) { say(r->st == 1 ? "CALISMA MASASI GEREKLI" : "OCAK GEREKLI"); return; }
        if (count_item(r->a) < r->an || (r->b && count_item(r->b) < r->bn) || (r->c && count_item(r->c) < r->cn) || (r->d && count_item(r->d) < r->dn)) { say("MALZEME YETERSIZ"); return; }
    }
    Slot back[36];
    memcpy(back, inv, sizeof(inv));
    if (mode == 1) { remove_item(r->a, r->an); if (r->b) remove_item(r->b, r->bn); if (r->c) remove_item(r->c, r->cn); if (r->d) remove_item(r->d, r->dn); }
    if (add_item(r->out, r->on)) { memcpy(inv, back, sizeof(inv)); say("ENVANTER DOLU"); }
    else { char b[48]; snprintf(b, sizeof(b), "%d %s", r->on, BI[r->out].n); say(b); snd(SN_CRAFT, 0.7f, 1.0f); }
}
/* menude gosterilen tarifler: 0 = hepsi, 1 = calisma masasi, 2 = ocak */
static int rlist[NREC], nrl;
static void build_recipes(int station) {
    nrl = 0;
    for (int i = 0; i < NREC; i++)
        if (!station || (station == 2 ? REC[i].st == 2 : REC[i].st != 2)) rlist[nrl++] = i;
}
/* envanterde tasi / yer degistir / ayni turu birlestir */
static void inv_pick(int s) {
    if (invHeld < 0) { if (inv[s].id) invHeld = s; return; }
    if (s != invHeld && inv[s].id == inv[invHeld].id && inv[s].n < maxs(inv[s].id)) {
        int t = maxs(inv[s].id) - inv[s].n;
        if (t > inv[invHeld].n) t = inv[invHeld].n;
        inv[s].n += t; inv[invHeld].n -= t;
        if (!inv[invHeld].n) memset(&inv[invHeld], 0, sizeof(Slot));
    } else { Slot t = inv[s]; inv[s] = inv[invHeld]; inv[invHeld] = t; }
    invHeld = -1;
}
static void inv_split(int s) {
    if (!inv[s].id || inv[s].n < 2) return;
    for (int i = 0; i < 36; i++) {
        int k = vis_slot_order(i);
        if (!inv[k].id) { int h = inv[s].n / 2; inv[k] = inv[s]; inv[k].n = h; inv[s].n -= h; return; }
    }
    say("BOS KUTU YOK");
}

/* ---- carpisma ---- */
static int partial_b(u8 b) { return is_bed(b) || is_chest(b) || is_door(b) || is_stair(b) || b == ALTAR; }
static int yt_furn_hit(float x, float y, float z, float hw, float h); /* yetinin mobilyalari */
static int box_hit(float x, float y, float z, float hw, float h) {
    if (yt_furn_hit(x, y, z, hw, h)) return 1;
    int x0 = (int)floorf(x - hw), x1 = (int)floorf(x + hw);
    int y0 = (int)floorf(y), y1 = (int)floorf(y + h);
    int z0 = (int)floorf(z - hw), z1 = (int)floorf(z + hw);
    for (int j = y0; j <= y1; j++) for (int k = z0; k <= z1; k++) for (int i = x0; i <= x1; i++)
    {
        u8 b = gb(i, j, k);
        if (!solid_b(b)) continue;
        if (!partial_b(b)) return 1;
        float q[6]; block_box(b, q);
        if (x + hw > i + q[0] && x - hw < i + q[3] && z + hw > k + q[2] && z - hw < k + q[5] && y + h > j + q[1] && y < j + q[4]) return 1;
        if (block_box2(b, q) && x + hw > i + q[0] && x - hw < i + q[3] && z + hw > k + q[2] && z - hw < k + q[5] && y + h > j + q[1] && y < j + q[4]) return 1;
    }
    return 0;
}
/* ayaklarin ustune inecegi en yuksek yuzey (yoksa mevcut yukseklik) */
static float floor_height(float x, float ny, float z, float hw, float cur) {
    float best = -1000;
    for (int j = (int)floorf(ny); j <= (int)floorf(cur); j++)
        for (int k = (int)floorf(z - hw); k <= (int)floorf(z + hw); k++)
            for (int i = (int)floorf(x - hw); i <= (int)floorf(x + hw); i++) {
                u8 b = gb(i, j, k);
                if (!solid_b(b)) continue;
                float qq[2][6]; int nbx = 1; block_box(b, qq[0]);
                if (block_box2(b, qq[1])) nbx = 2;
                for (int bi = 0; bi < nbx; bi++) {
                    const float *q = qq[bi];
                    if (!(x + hw > i + q[0] && x - hw < i + q[3] && z + hw > k + q[2] && z - hw < k + q[5])) continue;
                    float top = j + q[4];
                    if (top <= cur + 0.001f && top > best) best = top;
                }
            }
    return best > -999 ? best : cur;
}
/* blogun icinde kalan varlik (ustune kum dustu vb.) bir ust bosluga cikarilir */
static void unstick(Ent *e, float hw, float h) {
    if (!box_hit(e->x, e->y + 0.01f, e->z, hw - 0.01f, h - 0.02f)) return;
    float ny = floorf(e->y) + 1.0f;
    if (!box_hit(e->x, ny, e->z, hw, h)) { e->y = ny; e->vy = 0; }
}
static int phys_move(Ent *e, float hw, float h, float dt) {
    int blocked = 0;
    float nx = e->x + e->vx * dt;
    if (!box_hit(nx, e->y, e->z, hw, h)) e->x = nx; else { e->vx = 0; blocked = 1; }
    float nz = e->z + e->vz * dt;
    if (!box_hit(e->x, e->y, nz, hw, h)) e->z = nz; else { e->vz = 0; blocked = 1; }
    float ny = e->y + e->vy * dt;
    e->ground = 0;
    if (!box_hit(e->x, ny, e->z, hw, h)) e->y = ny;
    else {
        if (e->vy < 0) { e->ground = 1; e->impact = e->vy; e->y = floor_height(e->x, ny, e->z, hw, e->y); }
        e->vy = 0;
    }
    return blocked;
}

/* ---- esya / patlama ---- */
static void snd_at(int id, float x, float y, float z, float vol, float pitch);
static void spawn_item(u8 id, float x, float y, float z, float vx, float vy, float vz, float delay) {
    for (int i = 0; i < MAXITEM; i++)
        if (!items[i].alive) {
            Item *it = &items[i];
            memset(it, 0, sizeof(*it));
            it->alive = 1; it->id = id; it->n = 1; it->e.x = x; it->e.y = y; it->e.z = z;
            it->e.vx = vx; it->e.vy = vy; it->e.vz = vz; it->delay = delay;
            it->d = spawn_d; spawn_d = 0;
            return;
        }
}
static void hurt(float d) {
    if (mode == 0 || inv_t > 0 || state == ST_DEAD) return;
    if (devil_form) d *= 0.5f; /* Kara Seytan formu: yarim hasar */
    hp -= d; inv_t = 0.5f;
    snd(SN_HURT, 0.9f, 0.9f + rndf() * 0.2f);
    if (hp <= 0) { hp = 0; state = ST_DEAD; }
}
/* ---- degisiklik kuyruklari: su akisi ve dusen bloklar yalnizca komsusu degisince calisir ---- */
#define QMAX 4096
typedef struct { int a[2][QMAX]; int n, cur; u8 bit[NW / 8]; } Queue;
static Queue wq, gq;
static void q_push(Queue *q, int i) {
    if ((q->bit[i >> 3] & (1 << (i & 7))) || q->n >= QMAX) return;
    q->bit[i >> 3] |= 1 << (i & 7);
    q->a[q->cur][q->n++] = i;
}
static void q_clear(Queue *q) { q->n = 0; memset(q->bit, 0, sizeof(q->bit)); }
static void q_run(Queue *q, void (*fn)(int, int, int), int cap) {
    int n = q->n, c = q->cur;
    q->cur ^= 1; q->n = 0;
    for (int k = 0; k < n; k++) { int i = q->a[c][k]; q->bit[i >> 3] &= ~(1 << (i & 7)); }
    for (int k = 0; k < n; k++) {
        int i = q->a[c][k];
        if (k < cap) fn(i % WX, i / (WX * WZ), (i / WX) % WZ);
        else q_push(q, i);
    }
}
static void phys_notify(int x, int y, int z) {
    static const int D[7][3] = {{0,0,0},{1,0,0},{-1,0,0},{0,1,0},{0,-1,0},{0,0,1},{0,0,-1}};
    for (int k = 0; k < 7; k++) {
        int a = x + D[k][0], b = y + D[k][1], c = z + D[k][2];
        if (!inb(a, b, c)) continue;
        u8 v = world[IDX(a, b, c)];
        if (is_water(v)) q_push(&wq, IDX(a, b, c));
        else if (falls(v)) q_push(&gq, IDX(a, b, c));
    }
}

static u8 drop_of(u8 b) {
    if (is_bed(b)) return BED;
    if (is_chest(b)) return CHEST;
    if (is_door(b)) return DOOR;
    if (is_stair(b)) return stair_mat(b) ? STAIRC : STAIRW;
    if (is_farm(b)) return DIRT;
    if (b == SPAWNER) return AIR; /* kafes esya vermez */
    if (b == REQORE) return REQIEM;
    return b == STONE ? COBBLE : (b == GRASS ? DIRT : b);
}
static void spawn_stack(u8 id, int n, int d, float x, float y, float z) {
    spawn_d = d;
    for (int i = 0; i < MAXITEM; i++)
        if (!items[i].alive) {
            spawn_item(id, x, y, z, rndf() * 2 - 1, 2.5f, rndf() * 2 - 1, 0.4f);
            items[i].n = n;
            return;
        }
    spawn_d = 0;
}
/* bitki / ekin kirilinca birakilanlar (yalnizca hayatta kalma) */
static void plant_drop(int x, int y, int z, u8 b) {
    if (mode != 1) return;
    float cx = x + .5f, cy = y + .3f, cz = z + .5f;
    if (b >= WHEAT && b <= WHEAT_LAST) {
        if (b == WHEAT_LAST) { spawn_stack(WHEATI, 1, 0, cx, cy, cz); spawn_stack(SEEDS, 1 + rnd() % 3, 0, cx, cy, cz); }
        else spawn_stack(SEEDS, 1, 0, cx, cy, cz);
    } else if (b >= CARROT && b <= CARROT_LAST) spawn_stack(CARROTI, b == CARROT_LAST ? 2 + rnd() % 3 : 1, 0, cx, cy, cz);
    else if (b == TALLGRASS) {
        float q = rndf();
        if (q < 0.35f) spawn_stack(SEEDS, 1, 0, cx, cy, cz);
        else if (q < 0.41f) spawn_stack(STICK, 1, 0, cx, cy, cz);
    } else if (b == ROSE || b == DANDY) spawn_stack(b, 1, 0, cx, cy, cz);
}

/* ---- sandik ---- */
static Chest *chest_at(int x, int y, int z) {
    for (int i = 0; i < MAXCHEST; i++)
        if (chests[i].used && chests[i].dim == CDIM && chests[i].x == x && chests[i].y == y && chests[i].z == z) return &chests[i];
    return NULL;
}
static Chest *chest_new(int x, int y, int z) {
    Chest *c = chest_at(x, y, z);
    if (c) return c;
    for (int i = 0; i < MAXCHEST; i++)
        if (!chests[i].used) {
            c = &chests[i];
            memset(c, 0, sizeof(*c));
            c->used = 1; c->dim = CDIM; c->x = x; c->y = y; c->z = z;
            return c;
        }
    return NULL;
}
static void chest_spill(int x, int y, int z) {
    Chest *c = chest_at(x, y, z);
    if (!c) return;
    for (int k = 0; k < 27; k++)
        if (c->s[k].id && c->s[k].n) spawn_stack(c->s[k].id, c->s[k].n, c->s[k].d, x + .5f, y + .5f, z + .5f);
    c->used = 0;
}

/* ---- dusen kum ve cakil ---- */
typedef struct { int on; u8 id; int x, z; float y, vy; } Fall;
#define MAXFALL 160
static Fall fallers[MAXFALL];
static int fall_into(u8 b) { return b == AIR || is_water(b) || b == FIRE || is_plant(b); }
static void grav_check(int x, int y, int z) {
    u8 b = gb(x, y, z);
    if (!falls(b) || y <= 0 || !fall_into(gb(x, y - 1, z))) return;
    for (int i = 0; i < MAXFALL; i++)
        if (!fallers[i].on) {
            Fall *f = &fallers[i];
            f->on = 1; f->id = b; f->x = x; f->z = z; f->y = (float)y; f->vy = 0;
            sb(x, y, z, AIR);
            return;
        }
    q_push(&gq, IDX(x, y, z)); /* yer acilinca yeniden denenir */
}
static void fall_land(Fall *f, int y) {
    while (y < WY - 1 && !fall_into(gb(f->x, y, f->z)) && falls(gb(f->x, y, f->z))) y++;
    u8 t = gb(f->x, y, f->z);
    f->on = 0;
    if (fall_into(t) && inb(f->x, y, f->z)) {
        if (is_plant(t)) plant_drop(f->x, y, f->z, t);
        sb(f->x, y, f->z, f->id);
        snd_at(SN_SAND, f->x + .5f, y + .5f, f->z + .5f, 0.45f, 0.75f);
    } else spawn_stack(f->id, 1, 0, f->x + .5f, y + .5f, f->z + .5f);
}
static void update_fall(float dt) {
    for (int i = 0; i < MAXFALL; i++) {
        Fall *f = &fallers[i];
        if (!f->on) continue;
        float term = is_water(gb(f->x, (int)floorf(f->y + 0.5f), f->z)) ? -2.0f : -6.0f; /* yavas, gozle izlenebilir */
        f->vy -= 11.0f * dt;
        if (f->vy < term) f->vy = term;
        float ny = f->y + f->vy * dt;
        int cy = (int)floorf(ny);
        if (cy < 0 || !fall_into(gb(f->x, cy, f->z))) fall_land(f, cy + 1);
        else f->y = ny;
    }
}
/* kayit / boyut degisimi oncesi havadaki bloklar yerine oturtulur (alttan baslayarak) */
static void fall_land_all(void) {
    for (;;) {
        int best = -1;
        for (int i = 0; i < MAXFALL; i++) if (fallers[i].on && (best < 0 || fallers[i].y < fallers[best].y)) best = i;
        if (best < 0) return;
        Fall *f = &fallers[best];
        int y = (int)floorf(f->y);
        while (y > 0 && fall_into(gb(f->x, y - 1, f->z))) y--;
        fall_land(f, y);
    }
}

/* ---- akan su ----
 * WATER kaynaktir (seviye 8). Akan su seviyesi her blokta bir azalir, asagi akar,
 * destegi kesilirse kurur; iki kaynagin arasi yeni kaynak olur. */
static int wlevel(u8 b) { return (b == WATER || b == WFALL) ? 8 : (is_water(b) ? b - WFLOW + 1 : 0); }
static int water_replaces(u8 b) { return b == AIR || b == FIRE || is_plant(b); }
static const int HD[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};
static void set_water(int x, int y, int z, u8 b) {
    if (!inb(x, y, z)) return;
    u8 old = gb(x, y, z);
    sb_bg = 1;
    if (is_plant(old)) plant_drop(x, y, z, old);
    sb(x, y, z, b);
    sb_bg = 0;
}
static void water_update(int x, int y, int z) {
    u8 b = gb(x, y, z);
    if (!is_water(b)) return;
    for (int d = 0; d < 6; d++) { /* su lava degince lav obsidyene doner */
        int nx = x + FN[d][0], ny = y + FN[d][1], nz = z + FN[d][2];
        if (gb(nx, ny, nz) == LAVA) {
            set_water(nx, ny, nz, OBSID);
            snd_at(SN_SPLASH, nx + .5f, ny + .5f, nz + .5f, 0.5f, 1.7f);
        }
    }
    if (b != WATER) {
        u8 want = AIR;
        if (is_water(gb(x, y + 1, z))) want = WFALL;
        else {
            int best = 0, src = 0;
            for (int d = 0; d < 4; d++) {
                int nx = x + HD[d][0], nz = z + HD[d][1];
                u8 n = gb(nx, y, nz);
                if (!is_water(n)) continue;
                if (n == WATER) src++;
                else { /* havada dusen su yana beslemez */
                    u8 u = gb(nx, y - 1, nz);
                    if (water_replaces(u) || (is_water(u) && u != WATER)) continue;
                }
                if (wlevel(n) > best) best = wlevel(n);
            }
            u8 under = gb(x, y - 1, z);
            if (src >= 2 && (solid_b(under) || under == WATER)) want = WATER;
            else if (best > 1) want = WFLOW + best - 2;
        }
        if (want != b) { set_water(x, y, z, want); return; }
    }
    if (y <= 0) return;
    u8 under = gb(x, y - 1, z);
    if (water_replaces(under) || (is_water(under) && under != WATER && under != WFALL)) {
        set_water(x, y - 1, z, WFALL);
        if (b != WATER) return;
    } else if (under == WFALL && b != WATER) return;
    int lv = (b == WATER || b == WFALL) ? 7 : wlevel(b) - 1;
    if (lv <= 0) return;
    for (int d = 0; d < 4; d++) {
        int nx = x + HD[d][0], nz = z + HD[d][1];
        u8 n = gb(nx, y, nz);
        if (water_replaces(n) || (is_water(n) && n != WATER && wlevel(n) < lv)) set_water(nx, y, nz, WFLOW + lv - 1);
    }
}
/* (x,y,z) noktasindaki akintinin yonu; durgun suda sifir */
static void water_flow(float px, float py, float pz, float *fx, float *fz) {
    int x = (int)floorf(px), y = (int)floorf(py), z = (int)floorf(pz);
    *fx = *fz = 0;
    u8 b = gb(x, y, z);
    if (!is_water(b)) return;
    int lv = wlevel(b);
    for (int d = 0; d < 4; d++) {
        u8 n = gb(x + HD[d][0], y, z + HD[d][1]);
        int diff;
        if (is_water(n)) diff = lv - wlevel(n);
        else if (!solid_b(n) && is_water(gb(x + HD[d][0], y - 1, z + HD[d][1]))) diff = lv;
        else continue;
        *fx += HD[d][0] * diff; *fz += HD[d][1] * diff;
    }
    float l = sqrtf(*fx * *fx + *fz * *fz);
    if (l > 0) { *fx /= l; *fz /= l; }
}
/* nokta suyun icinde mi (akan suyun alcak yuzeyi hesaba katilir) */
static int in_lava(float px, float py, float pz) { return gb((int)floorf(px), (int)floorf(py), (int)floorf(pz)) == LAVA; }
static int in_water(float px, float py, float pz) {
    int x = (int)floorf(px), y = (int)floorf(py), z = (int)floorf(pz);
    u8 b = gb(x, y, z);
    if (!is_water(b)) return 0;
    return is_water(gb(x, y + 1, z)) || (py - y) * 256 < water_h(b);
}

/* ---- tarim: tarla nemi ve ekin buyumesi ---- */
typedef struct { int on, idx; float t, last; } Farm;
#define MAXFARM 4096
static Farm farms[MAXFARM];
static int farm_cur;
static void farm_add(int idx) {
    int slot = -1;
    for (int i = 0; i < MAXFARM; i++) {
        if (farms[i].on && farms[i].idx == idx) return;
        if (!farms[i].on && slot < 0) slot = i;
    }
    if (slot >= 0) { farms[slot].on = 1; farms[slot].idx = idx; farms[slot].t = 0; farms[slot].last = gt; }
}
static int farm_wet(int x, int y, int z) {
    for (int dy = 0; dy <= 1; dy++)
        for (int dz = -4; dz <= 4; dz++)
            for (int dx = -4; dx <= 4; dx++)
                if (is_water(gb(x + dx, y + dy, z + dz))) return 1;
    return 0;
}
static void farm_tick(void) {
    for (int k = 0; k < 16; k++) {
        Farm *f = &farms[farm_cur];
        farm_cur = (farm_cur + 1) % MAXFARM;
        if (!f->on) continue;
        float el = gt - f->last;
        f->last = gt;
        int x = f->idx % WX, y = f->idx / (WX * WZ), z = (f->idx / WX) % WZ;
        u8 b = gb(x, y, z);
        if (!is_farm(b)) { f->on = 0; continue; }
        int wet = farm_wet(x, y, z);
        sb_bg = 1;
        sb(x, y, z, wet ? FARM_WET : FARM);
        u8 up = gb(x, y + 1, z);
        if (is_crop(up) && ((up - WHEAT) & 3) < 3) { /* sulu tarlada asama basina ~18 sn */
            f->t += el * (wet ? 1.0f : 0.35f);
            if (f->t >= 15.0f + (hsh(x, y, z) & 7)) { f->t = 0; sb(x, y + 1, z, up + 1); }
        } else f->t = 0;
        sb_bg = 0;
    }
}
/* dunya yuklenince / boyut degisince listeler yeniden kurulur */
static void sim_rescan(void) {
    q_clear(&wq); q_clear(&gq);
    memset(farms, 0, sizeof(farms)); memset(fallers, 0, sizeof(fallers)); farm_cur = 0;
    for (int i = 0; i < NW; i++) {
        u8 b = world[i];
        if (is_farm(b)) farm_add(i);
        else if (is_water(b) && b != WATER) q_push(&wq, i);
    }
}

/* ---- blok degisince komsulara etkisi ---- */
/* ---- Zigher portali: obsidyen cerceve + ates ---- */
static int zp_air(u8 b) { return b == AIR || b == FIRE; }
static int zp_frm(u8 b) { return b == OBSID || b == CRYOBS; }
/* (x,y,z) bos hucresinden baslayip ic bosluklu dikdortgen cerceve arar. ax: 0 = X duzlemi, 1 = Z duzlemi.
 * Ic bosluk en az 2 genis x 3 yuksek, en cok 8x8; koseler gerekmez. */
static int zp_scan(int x, int y, int z, int ax, int *ox, int *oy, int *oz, int *ow, int *oh) {
    int sx = ax == 0, sz = ax == 1, n = 0, k = 0;
    while (n < 10 && zp_air(gb(x, y - 1, z))) { y--; n++; }
    while (k < 10 && zp_air(gb(x - sx * (k + 1), y, z - sz * (k + 1)))) k++;
    int x0 = x - sx * k, z0 = z - sz * k, w = 1, h = 1;
    while (w < 10 && zp_air(gb(x0 + sx * w, y, z0 + sz * w))) w++;
    while (h < 10 && zp_air(gb(x0, y + h, z0))) h++;
    if (w < 2 || w > 8 || h < 3 || h > 8) return 0;
    for (int i = -1; i <= w; i++)
        for (int j = -1; j <= h; j++) {
            int edge = (i == -1 || i == w || j == -1 || j == h);
            if (edge && (i == -1 || i == w) && (j == -1 || j == h)) continue; /* koseler */
            u8 b = gb(x0 + sx * i, y + j, z0 + sz * i);
            if (edge ? !zp_frm(b) : !zp_air(b)) return 0;
        }
    *ox = x0; *oy = y; *oz = z0; *ow = w; *oh = h;
    return 1;
}
/* (x,y,z) hucresine ates dustu: bir obsidyen cerceve icindeyse portal acilir */
static int zp_light(int x, int y, int z) {
    if (cur_dim == 1 || !zp_air(gb(x, y, z))) return 0;
    for (int ax = 0; ax < 2; ax++) {
        int ox, oy, oz, w, h;
        if (!zp_scan(x, y, z, ax, &ox, &oy, &oz, &w, &h)) continue;
        for (int i = 0; i < w; i++)
            for (int j = 0; j < h; j++) sb(ox + (ax == 0 ? i : 0), oy + j, oz + (ax == 1 ? i : 0), ZPORTAL);
        snd(SN_PORTAL, 1.0f, 1.3f);
        say("ZIGHER PORTALI ACILDI!");
        return 1;
    }
    return 0;
}
/* cerceve blogu kirilinca bitisik portal hucreleri soner */
static void zp_collapse(int x, int y, int z) {
    static int stk[256][3];
    int top = 0;
#define ZP_PUSH(X, Y, Z) do { if (gb(X, Y, Z) == ZPORTAL && top < 256) { sb(X, Y, Z, AIR); stk[top][0] = (X); stk[top][1] = (Y); stk[top][2] = (Z); top++; } } while (0)
    for (int d = 0; d < 6; d++) ZP_PUSH(x + FN[d][0], y + FN[d][1], z + FN[d][2]);
    while (top > 0) {
        top--;
        int cx = stk[top][0], cy = stk[top][1], cz = stk[top][2];
        for (int d = 0; d < 6; d++) ZP_PUSH(cx + FN[d][0], cy + FN[d][1], cz + FN[d][2]);
    }
#undef ZP_PUSH
}
static void block_changed(int x, int y, int z, u8 was, u8 now) {
    if (zp_frm(was) && !zp_frm(now)) zp_collapse(x, y, z);
    u8 up = gb(x, y + 1, z);
    if (is_plant(up) && !can_stay(up, now)) { plant_drop(x, y + 1, z, up); sb(x, y + 1, z, AIR); }
    if (is_door(up) && !((up - DOOR) & 8) && !solid_b(now)) { /* destegi giden kapi dusurulur */
        if (mode == 1) spawn_stack(DOOR, 1, 0, x + .5f, y + 1.5f, z + .5f);
        sb(x, y + 1, z, AIR);
    }
    if (is_bed(was) && !is_bed(now)) { /* yatagin diger yarisi da gider */
        int dir = (was - BED) & 3, head = (was - BED) >= 4;
        int ox = x + (head ? -BDX[dir] : BDX[dir]), oz = z + (head ? -BDZ[dir] : BDZ[dir]);
        if (gb(ox, y, oz) == BED + dir + (head ? 0 : 4)) sb(ox, y, oz, AIR);
    }
    if (is_door(was) && !is_door(now)) { /* kapinin diger yarisi */
        int half = (was - DOOR) & 8, oy = half ? y - 1 : y + 1;
        u8 o = gb(x, oy, z);
        if (is_door(o) && ((o - DOOR) & 8) != half) sb(x, oy, z, AIR);
    }
    if (is_chest(was) && !is_chest(now)) chest_spill(x, y, z);
    if (is_farm(now)) farm_add(IDX(x, y, z));
    if (solid_b(now) && y > 0 && is_farm(gb(x, y - 1, z))) sb(x, y - 1, z, DIRT);
    phys_notify(x, y, z);
}

/* ---- ates / yanan TNT / parcaciklar ---- */
typedef struct { int on, x, y, z; float life, tick; } Fire;
typedef struct { int on; Ent e; float fuse; } PTnt;
typedef struct { int on; float x, y, z, vx, vy, vz, life; u8 id; } Part;
#define MAXFIRE 128
#define MAXPTNT 32
#define MAXPART 96
static Fire fires[MAXFIRE];
static PTnt ptnts[MAXPTNT];
static Part parts[MAXPART];
static int flammable(u8 b) { return b == LOG || b == PLANKS || b == LEAVES || b == BOOKS || b == WORKBENCH || b == WOOL || is_bed(b) || is_plant(b) || is_chest(b) || is_door(b); }
static void reset_entities(void) {
    memset(mobs, 0, sizeof(mobs)); memset(items, 0, sizeof(items));
    memset(fires, 0, sizeof(fires)); memset(ptnts, 0, sizeof(ptnts)); memset(parts, 0, sizeof(parts));
    memset(fallers, 0, sizeof(fallers));
    brk_p = 0; brk_x = -1; eatT = 0; invHeld = -1; open_ch = -1;
    sd_reset(); yt_reset(); memset(&fbs, 0, sizeof(fbs)); fb_on = fb_near = fb_have = 0; ex_scanned = ws_on = plk_on = 0; dz_scanned = dz_on = 0; dz_pt = 0; vl_n = -1; memset(arrows, 0, sizeof(arrows)); dhT = dsT = -1; dashChg = dashT = biteT = 0; mouthT = -1; dashAir = dashLock = 0; bowT = 0; spinning = 0; plk_beacon = 0; /* Kurucu Baba: yeni dunya / yukleme */
}
static void set_fire(int x, int y, int z) {
    for (int i = 0; i < MAXFIRE; i++) if (!fires[i].on) {
        Fire *f = &fires[i];
        f->on = 1; f->x = x; f->y = y; f->z = z; f->life = 2.5f + rndf() * 2.5f; f->tick = 0.3f;
        sb(x, y, z, FIRE);
        zp_light(x, y, z); /* herhangi bir ates obsidyen cerceveyi yakar */
        return;
    }
}
/* dunyadaki bir noktadan gelen ses: uzaklikla kisilir, yone gore saga / sola kayar */
static void snd_at(int id, float x, float y, float z, float vol, float pitch) {
    float dx = x - pl.x, dy = y - pl.y - 1.0f, dz = z - pl.z, d = sqrtf(dx * dx + dy * dy + dz * dz);
    float range = id == SN_BOOM ? 48.0f : 22.0f;
    if (d > range) return;
    float pan = d > 0.5f ? (dx * cosf(yaw) - dz * sinf(yaw)) / d : 0;
    snd_pan(id, vol * (1.0f - d / range), pitch, pan * 0.7f);
}
static void add_fire(int x, int y, int z) { if (inb(x, y, z) && gb(x, y, z) == AIR) set_fire(x, y, z); }
static void prime_tnt(int x, int y, int z, float fuse) {
    sb(x, y, z, AIR);
    snd_at(SN_FUSE, x + .5f, y + .5f, z + .5f, 0.8f, 1.0f);
    for (int i = 0; i < MAXPTNT; i++) if (!ptnts[i].on) {
        PTnt *p = &ptnts[i];
        memset(p, 0, sizeof(*p));
        p->on = 1; p->e.x = x + .5f; p->e.y = (float)y; p->e.z = z + .5f;
        p->e.vy = 3; p->e.vx = (rndf() - .5f) * 2; p->e.vz = (rndf() - .5f) * 2; p->fuse = fuse;
        return;
    }
}
static void spawn_particles(int x, int y, int z, u8 b) {
    if (!is_block(b)) return;
    for (int n = 0; n < 7; n++) for (int i = 0; i < MAXPART; i++) if (!parts[i].on) {
        Part *p = &parts[i];
        p->on = 1; p->id = b; p->life = .5f + rndf() * .5f;
        p->x = x + .2f + rndf() * .6f; p->y = y + .2f + rndf() * .6f; p->z = z + .2f + rndf() * .6f;
        p->vx = (rndf() - .5f) * 4; p->vy = rndf() * 4 + 1; p->vz = (rndf() - .5f) * 4;
        break;
    }
}
static void explode(int cx, int cy, int cz, int r, int depth) {
    yt_noise(cx, cy, cz, 5.0f);
    snd_at(SN_BOOM, cx + .5f, cy + .5f, cz + .5f, 1.0f, 0.85f + rndf() * 0.3f);
    for (int dz = -r; dz <= r; dz++) for (int dy = -r; dy <= r; dy++) for (int dx = -r; dx <= r; dx++) {
        if (dx * dx + dy * dy + dz * dz > r * r + 1) continue;
        int x = cx + dx, y = cy + dy, z = cz + dz;
        u8 b = gb(x, y, z);
        if (b == AIR || unbreakable(b) || !inb(x, y, z)) continue;
        sb(x, y, z, AIR);
        if (b == TNT) prime_tnt(x, y, z, 0.3f + rndf() * 0.9f);
        else if (mode == 1 && (rnd() & 7) == 0 && !is_water(b) && b != FIRE && !is_bed(b) && !is_plant(b) && !is_door(b))
            spawn_item(drop_of(b), x + .5f, y + .5f, z + .5f, rndf() * 4 - 2, 4, rndf() * 4 - 2, 0.5f);
    }
    float px = pl.x - cx - .5f, py = pl.y + 1 - cy - .5f, pz = pl.z - cz - .5f;
    float d = sqrtf(px * px + py * py + pz * pz);
    if (d < 7 && d > 0.01f) { hurt((1 - d / 7) * 14); pl.vx += px / d * 12; pl.vy += 6; pl.vz += pz / d * 12; }
    for (int i = 0; i < MAXMOB; i++) if (mobs[i].alive) {
        float mx = mobs[i].e.x - cx, my = mobs[i].e.y - cy, mz = mobs[i].e.z - cz;
        if (mx * mx + my * my + mz * mz < 49) mobs[i].alive = 0;
    }
    boss_blast(cx, cy, cz);
    if (cur_dim == 3 && dev.on && !dev.dead && dev.rise >= 1.0f) /* TNT Kara Seytan'in elini de hasarlar */
        for (int h = 0; h < 2; h++) {
            float ex = dev.h[h][0] - cx, ey = dev.h[h][1] - cy, ez = dev.h[h][2] - cz;
            if (ex * ex + ey * ey + ez * ez < 14.0f * 14.0f) devil_hit(h, 14.0f);
        }
    if (cur_dim == 3 && dev.on && !dev.dead && (dev.hs == HS_FLY || dev.hs == HS_STUN)) {
        float ex = dev.hx - cx, ey = dev.hy - cy, ez = dev.hz - cz;
        if (ex * ex + ey * ey + ez * ez < 20.0f * 20.0f) devil_hit(2, 14.0f);
    }
}

/* ---------------- yapilar: sandik ganimetleri, magara kapisi, kirik portal ---------------- */
typedef struct { u8 id, lo, hi, w; } Loot;
static const Loot LOOT_C[] = {{STICK,2,6,10},{PLANKS,4,12,10},{SEEDS,2,6,9},{CARROTI,1,4,7},{BREAD,1,3,8},{APPLE,1,3,8},{COAL,2,6,10},{FLINT,1,3,5},{WOOL,1,3,4}};
static const Loot LOOT_M[] = {{INGOT_I,1,4,10},{POWDER,1,4,6},{INGOT_G,1,3,5},{GLOW,2,6,5},{BUCKET,1,1,3},{HOE,1,1,2},{SHEARS,1,1,2},{TNT,1,3,2}};
static const Loot LOOT_R[] = {{DIAMOND,1,2,10},{TOOL0+2,1,1,5},{TOOL0+14,1,1,4},{GOLDB,1,1,3},{OBSID,1,3,3}};
static const Loot LOOT_D[] = {{INGOT_I,2,5,10},{INGOT_G,1,3,6},{COAL,4,10,8},{BREAD,2,5,8},{POWDER,2,5,6},{TNT,2,4,3},{GLOW,3,6,5},{OBSID,2,4,7},{DIAMOND,1,2,3},{BUCKET,1,1,3},{TOOL0+1,1,1,3},{TOOL0+13,1,1,2},{APPLE,2,4,6},{FLINT,2,5,4}};
static void loot_put(Chest *c, u8 id, int n) {
    int s = rnd() % 27;
    for (int k = 0; k < 27; k++, s = (s + 7) % 27)
        if (!c->s[s].id) { c->s[s].id = id; c->s[s].n = n; c->s[s].d = 0; return; }
}
static void loot_roll(Chest *c, const Loot *t, int cnt, int rolls) {
    int total = 0;
    for (int i = 0; i < cnt; i++) total += t[i].w;
    while (rolls-- > 0) {
        int q = rnd() % total, i = 0;
        while (q >= t[i].w) q -= t[i++].w;
        loot_put(c, t[i].id, t[i].lo + rnd() % (t[i].hi - t[i].lo + 1));
    }
}
#define NL(t) ((int)(sizeof(t) / sizeof(t[0])))
static void wset(int x, int y, int z, u8 b) { if (inb(x, y, z)) world[IDX(x, y, z)] = b; }
/* tur: 0 magara, 1 baslangic kampi, 2 kirik portal */
static void gen_chest(int x, int y, int z, int kind) {
    Chest *c = chest_new(x, y, z);
    if (!c) return;
    wset(x, y, z, CHEST + (kind == 2 ? 2 : (kind == 1 ? 3 : rnd() % 4)));
    if (kind == 0) {
        loot_roll(c, LOOT_C, NL(LOOT_C), 3 + rnd() % 2);
        loot_roll(c, LOOT_M, NL(LOOT_M), 1 + rnd() % 2);
        if (rnd() % 100 < 35) loot_roll(c, LOOT_R, NL(LOOT_R), 1);
    } else if (kind == 3) { /* yeralti canavar odasi */
        loot_roll(c, LOOT_D, NL(LOOT_D), 4 + rnd() % 3);
        loot_roll(c, LOOT_C, NL(LOOT_C), 1 + rnd() % 2);
        if (rnd() % 100 < 45) loot_roll(c, LOOT_R, NL(LOOT_R), 1);
    } else if (kind == 1) {
        loot_put(c, BREAD, 4); loot_put(c, SEEDS, 8); loot_put(c, CARROTI, 4); loot_put(c, BUCKET, 1);
        loot_put(c, HOE, 1); loot_put(c, PLANKS, 16);
        loot_roll(c, LOOT_C, NL(LOOT_C), 2);
    } else {
        loot_put(c, DIAMOND, 1); loot_put(c, INGOT_G, 4 + rnd() % 4); loot_put(c, OBSID, 3 + rnd() % 3);
        loot_put(c, FSTEEL, 1);
        loot_roll(c, LOOT_M, NL(LOOT_M), 2); loot_roll(c, LOOT_R, NL(LOOT_R), 1);
    }
}
static int veg(u8 b) { return b == LOG || b == LEAVES || b == CACTUS || is_plant(b); }
static void clear_veg(int cx, int cz, int rx, int rz, int y0) {
    for (int z = cz - rz; z <= cz + rz; z++)
        for (int x = cx - rx; x <= cx + rx; x++)
            for (int y = y0; y < WY; y++)
                if (inb(x, y, z) && veg(world[IDX(x, y, z)])) world[IDX(x, y, z)] = AIR;
}
/* alttaki bosluklari doldurur (yapi havada kalmasin) */
static void fill_down(int x, int y, int z, u8 b) {
    for (; y > 0 && inb(x, y, z) && !solid_b(world[IDX(x, y, z)]); y--) world[IDX(x, y, z)] = b;
}
/* dogma noktasina yakin, duz ve kuru bir yer arar */
static void find_site(int mind, int maxd, int r, int lox, int hix, int loz, int hiz, int avx, int avz, int avr, int *ox, int *oy, int *oz) {
    int best = 1 << 30;
    *ox = lox; *oz = loz; *oy = SEA + 2;
    for (int t = 0; t < 700; t++) {
        float a = rndf() * 2 * PI, d = mind + rndf() * (maxd - mind) + (t > 500 ? 20 : 0);
        int x = (int)(wspawnx + cosf(a) * d), z = (int)(wspawnz + sinf(a) * d);
        if (x < lox || x > hix || z < loz || z > hiz) continue;
        if (avr && (x - avx) * (x - avx) + (z - avz) * (z - avz) < avr * avr) continue;
        float dsx = x - wspawnx, dsz = z - wspawnz;
        if (dsx * dsx + dsz * dsz < mind * mind * 0.8f) continue;
        int sum = 0, cnt = 0, water = 0;
        for (int dz = -r; dz <= r; dz += 2)
            for (int dx = -r; dx <= r; dx += 2) { int h = hmap[x + dx + WX * (z + dz)]; sum += h; cnt++; if (h <= SEA) water++; }
        int avg = sum / cnt, dev = 0;
        for (int dz = -r; dz <= r; dz += 2)
            for (int dx = -r; dx <= r; dx += 2) dev += abs(hmap[x + dx + WX * (z + dz)] - avg);
        int score = water * 40 + dev;
        if (score < best) { best = score; *ox = x; *oz = z; *oy = avg + 1; }
    }
}
/* ---- dunya kenari dag seti + magara yerlesimi ----
 * Dunyanin dort kenarinda RIM_W blok genisliginde dag duvari yukselir. Magara kapisi zorunlu olarak
 * kuzey kenardaki bu dagin onunde durur (kapi guneye bakar, dag kapinin arkasinda yukselir):
 *   CAVE_PLACE 1: kuzey kenarin tam ortasi,  2: kuzey bati ya da kuzey dogu kose,  0: rastgele secim */
#define CAVE_PLACE 0
#define CAVE_EDGE_Z 11
/* (x,z) sutununun dag duvariyla yukselmis yuksekligi; kapinin onundeki koridor bos birakilir */
static int rim_height(int x, int z, int h) {
    int e = z; /* dag yalnizca kapinin bulundugu kuzey kenarda yukselir */
    if (e >= RIM_W) return h;
    float t = 1.0f - (float)e / RIM_W, s = t * t * (3 - 2 * t);
    if (cave.on && z >= cave.z + 1) { /* kapinin onu acik kalir, yanlarda dag baslar; koridor uzakta yumusakca soner */
        float side = clampf((abs(x - cave.x) - 5) / 7.0f, 0, 1);
        float fade = clampf((cave.z + 40 - z) / 16.0f, 0, 1);
        s *= 1.0f - (1.0f - side) * fade;
    }
    float hp = 44 + fbm2(x * 0.06f + 300, z * 0.06f + 300) * 14;
    int top = h + (int)(fmaxf(0, hp - h) * s + 0.5f);
    return top > WY - 4 ? WY - 4 : top;
}
/* kapinin onundeki alani kapi seviyesine esitler; cevreye yumusak gecis */
static void grade_plaza(void) {
    int sy = cave.y - 1; /* yuzey blogu */
    for (int z = cave.z + 1; z <= cave.z + 30; z++)
        for (int x = cave.x - 18; x <= cave.x + 18; x++) {
            if (x < 1 || x >= WX - 1 || z >= WZ - 1) continue;
            int ds = abs(x - cave.x) - 7;
            if (z - cave.z - 14 > ds) ds = z - cave.z - 14;
            if (ds < 0) ds = 0;
            float b = clampf(ds / 10.0f, 0, 1);
            b = b * b * (3 - 2 * b);
            int h = hmap[x + WX * z], hn = (int)(sy * (1 - b) + h * b + 0.5f);
            for (int y = (hn < h ? hn : h) + 1; y < WY; y++)
                if (veg(world[IDX(x, y, z)])) world[IDX(x, y, z)] = AIR;
            if (hn == h) continue;
            if (hn > h) for (int y = h; y < hn; y++) world[IDX(x, y, z)] = DIRT;
            else for (int y = hn + 1; y <= h; y++) world[IDX(x, y, z)] = AIR;
            world[IDX(x, hn, z)] = hn > SEA + 1 ? GRASS : SAND;
            hmap[x + WX * z] = hn;
        }
}
/* ---- bagimsiz tepeler: dunyanin her yerine degil, sayili yerlere (kiyi yarimadalari dahil) ---- */
#define MAXPEAK 6
static short pk_x[MAXPEAK], pk_z[MAXPEAK], pk_r[MAXPEAK], pk_t[MAXPEAK];
static int npk;
static int water_pct(int x, int z, int r) {
    int w = 0, c = 0;
    for (int dz = -r; dz <= r; dz += 2)
        for (int dx = -r; dx <= r; dx += 2) {
            int xx = x + dx, zz = z + dz;
            if (xx < 0 || zz < 0 || xx >= WX || zz >= WZ) continue;
            c++; if (hmap[xx + WX * zz] <= SEA) w++;
        }
    return c ? w * 100 / c : 100;
}
static void pick_peaks(void) {
    int want_island = 1, want_land = 1;
    npk = 0;
    for (int t = 0; t < 2000 && npk < MAXPEAK && (want_island > 0 || want_land > 0); t++) {
        int r = 7 + rnd() % 5, x = 16 + rnd() % (WX - 32), z = 16 + rnd() % (WZ - 32);
        if (hmap[x + WX * z] <= SEA + 1 || lay_zone[x + WX * z] >= 2) continue;
        float sx = x - wspawnx, sz = z - wspawnz;
        if (sx * sx + sz * sz < 26 * 26) continue;
        if (cave.on && (x - cave.x) * (x - cave.x) + (z - cave.z) * (z - cave.z) < 30 * 30) continue;
        int ok = 1;
        for (int i = 0; i < npk; i++) { int ddx = x - pk_x[i], ddz = z - pk_z[i]; if (ddx * ddx + ddz * ddz < 28 * 28) ok = 0; }
        if (!ok) continue;
        int wp = water_pct(x, z, r + 4), island = wp >= 30 && wp <= 85;
        if (island) { if (want_island <= 0) continue; }
        else if (wp > 10 || want_land <= 0) continue;
        if (island) want_island--; else want_land--;
        pk_x[npk] = x; pk_z[npk] = z; pk_r[npk] = r; pk_t[npk] = 38 + rnd() % 14; npk++;
    }
}
static void raise_peaks(void) {
    for (int p = 0; p < npk; p++)
        for (int z = pk_z[p] - pk_r[p]; z <= pk_z[p] + pk_r[p]; z++)
            for (int x = pk_x[p] - pk_r[p]; x <= pk_x[p] + pk_r[p]; x++) {
                if (x < 1 || z < 1 || x >= WX - 1 || z >= WZ - 1) continue;
                float dx = x - pk_x[p], dz = z - pk_z[p], d = sqrtf(dx * dx + dz * dz);
                int h = hmap[x + WX * z];
                if (d >= pk_r[p] || h <= SEA) continue;
                float t = 1.0f - d / pk_r[p], sm = t * t * (3 - 2 * t);
                float tp = pk_t[p] + (fbm2(x * 0.12f + 40, z * 0.12f + 40) - 0.5f) * 5;
                int top = h + (int)(fmaxf(0, tp - h) * sm + 0.5f);
                if (top <= h) continue;
                if (top > WY - 4) top = WY - 4;
                for (int y = h + 1; y < WY; y++) if (veg(world[IDX(x, y, z)])) world[IDX(x, y, z)] = AIR;
                for (int y = h; y <= top; y++) {
                    u8 b = STONE;
                    if (y == top) b = top > 44 ? SNOW : (top > 36 ? STONE : GRASS);
                    else if (y >= top - 2 && top <= 36) b = DIRT;
                    world[IDX(x, y, z)] = b;
                }
                hmap[x + WX * z] = top;
            }
}
static void raise_rim(void) {
    for (int z = 0; z < WZ; z++)
        for (int x = 0; x < WX; x++) {
            int h = hmap[x + WX * z], top = rim_height(x, z, h);
            if (top <= h) continue;
            for (int y = h + 1; y < WY; y++)
                if (veg(world[IDX(x, y, z)])) world[IDX(x, y, z)] = AIR;
            int near_cave = abs(x - cave.x) <= 12 && z <= cave.z + 1; /* kapi yamaciyla ayni kaya */
            for (int y = h; y <= top; y++) {
                u8 b = STONE;
                if (near_cave) b = vn3(x * 0.37f, y * 0.45f, z * 0.37f) > 0.66f ? DARKROCK : ROCK;
                else if (y == top && top > 44) b = SNOW;
                world[IDX(x, y, z)] = b;
            }
            hmap[x + WX * z] = top;
        }
}
/* magara kapisi: kuzey kenar dagin onunde, tam ortada ya da koseye yakin */
static void pick_cave_site(void) {
    int place = CAVE_PLACE;
    if (!place) place = 1 + (int)(rnd() & 1);
    cave.z = CAVE_EDGE_Z;
    cave.x = place == 1 ? WX / 2 : ((rnd() & 1) ? 14 : WX - 15);
    int sum = 0, cnt = 0;
    for (int z = cave.z + 2; z <= cave.z + 14; z += 2)
        for (int x = cave.x - 6; x <= cave.x + 6; x += 2) { sum += hmap[x + WX * z]; cnt++; }
    cave.y = sum / cnt + 1;
    if (cave.y < SEA + 3) cave.y = SEA + 3;
    if (cave.y > SEA + 9) cave.y = SEA + 9;
    cave.on = 1;
}
/* cizimdeki magara girisi: kaya yamaci, koyu tas cerceve, muhurlu kapi, arkasinda kara portal.
 * Kapi guneye (+z) bakar; onu yosunlu zemin, sunak tasi kapidan uc blok ileride. */
static void build_cave(int ax, int ay, int az, int dark) {
    for (int dz = -8; dz <= 11; dz++)
        for (int dx = -10; dx <= 10; dx++) {
            int x = ax + dx, z = az + dz;
            for (int y = ay; y < WY; y++)
                if (inb(x, y, z) && (veg(world[IDX(x, y, z)]) || is_water(world[IDX(x, y, z)]))) world[IDX(x, y, z)] = AIR;
            if (dz >= 1 && dz <= 8 && abs(dx) <= 6) { /* duz giris alani */
                for (int y = ay; y < ay + 14; y++) wset(x, y, z, AIR);
                wset(x, ay - 1, z, MOSS);
                fill_down(x, ay - 2, z, DIRT);
            } else if (dz > 8 && abs(dx) <= 3) { /* yaklasma yolu: yuksek araziyi basamakla ac */
                for (int y = ay + dz - 8; y < ay + 14; y++) wset(x, y, z, AIR);
                fill_down(x, ay - 1, z, DIRT);
            }
        }
    for (int dz = -7; dz <= 0; dz++)
        for (int dx = -9; dx <= 9; dx++) {
            int h = 11 - (dx * dx) / 9 - (-dz > 3 ? (-dz - 3) * 2 : 0) + (int)(hsh(ax + dx, 77, az + dz) % 3) - 1;
            if (h < 1) continue;
            for (int y = ay - 1; y < ay - 1 + h; y++)
                wset(ax + dx, y, az + dz, vn3((ax + dx) * 0.37f, y * 0.45f, (az + dz) * 0.37f) > 0.66f ? DARKROCK : ROCK);
            fill_down(ax + dx, ay - 2, az + dz, STONE);
        }
    for (int dz = -4; dz <= 0; dz++)
        for (int y = -1; y <= 5; y++)
            for (int dx = -2; dx <= 2; dx++) {
                int inner = abs(dx) <= 1 && y >= 0 && y <= 4;
                u8 b = FRAME;
                if (inner && dz >= -2 && dz <= -1) b = AIR;
                if (inner && dz == -3) b = PORTAL;
                if (inner && dz == 0) b = dark ? AIR : SEAL;
                wset(ax + dx, ay + y, az + dz, b);
            }
    if (!dark) wset(ax, ay, az + 3, ALTAR);
    static const signed char BL[6][3] = {{-5,0,1}, {-4,0,1}, {-5,1,1}, {-6,0,1}, {-5,0,2}, {-6,1,1}};
    for (int i = 0; i < 6; i++) wset(ax + BL[i][0], ay + BL[i][1], az + BL[i][2], DARKROCK);
}
static void build_ruin(int ax, int ay, int az) {
    clear_veg(ax, az, 8, 7, ay);
    for (int dz = -4; dz <= 4; dz++)
        for (int dx = -5; dx <= 5; dx++) {
            int x = ax + dx, z = az + dz;
            float d = sqrtf(dx * dx * 0.7f + dz * dz * 1.2f);
            if (d > 4.6f) continue;
            for (int y = ay; y < ay + 8; y++) wset(x, y, z, AIR);
            int nether = (abs(dx) <= 2 && abs(dz) <= 1) || (int)(hsh(x, 31, z) % 100) < (int)(105 - d * 24);
            wset(x, ay - 1, z, nether ? NETHER : GRASS);
            fill_down(x, ay - 2, z, DIRT);
        }
    for (int h = 0; h <= 4; h++) /* 4x5 cerceve, bir kosesi yikik */
        for (int dx = -1; dx <= 2; dx++) {
            if (!(dx == -1 || dx == 2 || h == 0 || h == 4)) continue;
            if ((dx >= 1 && h == 4) || (dx == 2 && h == 3) || (dx == -1 && h == 2)) continue;
            wset(ax + dx, ay + h, az, (hsh(ax + dx, h, az) % 4 == 0 || (dx == -1 && h == 3)) ? CRYOBS : OBSID);
        }
    wset(ax + 3, ay, az + 1, OBSID); wset(ax + 3, ay, az + 2, CRYOBS); wset(ax + 1, ay, az - 2, OBSID);
    wset(ax - 3, ay, az - 1, NETHER); wset(ax - 3, ay + 1, az - 1, GOLDB);
    wset(ax + 2, ay - 1, az + 2, MAGMA); wset(ax - 2, ay - 1, az - 2, MAGMA); wset(ax + 4, ay - 1, az - 1, MAGMA);
    gen_chest(ax - 2, ay, az + 2, 2);
}
/* ---- KARA SHEERHA arenasi: karanlik dunyada duz, daire seklinde alan; kenarda 8 sutun ---- */
static void boss_pillar_pos(int k, int *px, int *pz) {
    float a = k * (2 * PI / 8) + PI / 8;
    *px = boss.cx + (int)floorf(cosf(a) * 15.5f + 0.5f);
    *pz = boss.cz + (int)floorf(sinf(a) * 15.5f + 0.5f);
}
static void boss_pillars_raw(u8 *w, int on) { /* sutun tepeleri: yanarsa arena aydinlanir */
    for (int k = 0; k < 8; k++) {
        int px, pz; boss_pillar_pos(k, &px, &pz);
        if (inb(px, boss.cy + 4, pz)) w[IDX(px, boss.cy + 4, pz)] = on ? GLOW : DARKROCK;
    }
}
static void boss_pillars_sb(int on) { /* oyun icinde (karanlik dunyadayken) */
    if (cur_dim != 1) return;
    for (int k = 0; k < 8; k++) {
        int px, pz; boss_pillar_pos(k, &px, &pz);
        if (gb(px, boss.cy + 4, pz) == GLOW || gb(px, boss.cy + 4, pz) == DARKROCK) sb(px, boss.cy + 4, pz, on ? GLOW : DARKROCK);
    }
}
static void boss_setup(void) { /* kapinin konumuna gore arena yeri; boss sifirlanir */
    memset(&boss, 0, sizeof(boss));
    boss.on = cave.on;
    boss.cx = (int)clampf((float)cave.x, 26, WX - 27);
    boss.cz = cave.z + 62; if (boss.cz > WZ - 36) boss.cz = WZ - 36;
    boss.cy = cave.y;
    boss.x = boss.cx + .5f; boss.z = boss.cz + .5f; boss.y = (float)boss.cy; boss.yaw = PI; boss.hp = BOSS_HP;
}
static void boss_build_arena(u8 *w) {
    int cx = boss.cx, cz = boss.cz, fy = boss.cy - 1, ext = ARENA_R + 12;
    for (int z = cz - ext; z <= cz + ext; z++)
        for (int x = cx - ext; x <= cx + ext; x++) {
            if (x < 1 || z < 1 || x >= WX - 1 || z >= WZ - 1) continue;
            float dx = (float)(x - cx), dz = (float)(z - cz), d = sqrtf(dx * dx + dz * dz);
            if (d > ext) continue;
            int ht = 0;
            for (int y = WY - 1; y > 0; y--) if (w[IDX(x, y, z)] != AIR) { ht = y; break; }
            float b = clampf((d - (ARENA_R + 2)) / 10.0f, 0, 1); b = b * b * (3 - 2 * b);
            int hn = (int)(fy * (1 - b) + ht * b + 0.5f);
            if (hn < 2) hn = 2;
            if (hn > WY - 20) hn = WY - 20;
            if (hn > ht) { for (int y = ht + 1; y <= hn; y++) w[IDX(x, y, z)] = STONE; }
            else for (int y = hn + 1; y <= ht; y++) w[IDX(x, y, z)] = AIR;
            if (d <= ARENA_R + 2) for (int y = hn + 1; y <= hn + 14 && y < WY; y++) w[IDX(x, y, z)] = AIR;
            u8 top = STONE;
            if (d <= ARENA_R) {
                top = (hsh(x, 3, z) % 9 == 0) ? STONE : DARKROCK;
                if (d > ARENA_R - 1.2f || fabsf(d - 8.0f) < 0.6f) top = OBSID; /* dis halka ve ic halka */
            }
            w[IDX(x, hn, z)] = top;
        }
    w[IDX(cx, fy, cz)] = FRAME; /* isaret blogu: FRAME = boss yasiyor, BEDROCK = yenildi */
    for (int k = 0; k < 8; k++) {
        int px, pz; boss_pillar_pos(k, &px, &pz);
        for (int y = boss.cy; y <= boss.cy + 4; y++) if (inb(px, y, pz)) w[IDX(px, y, pz)] = DARKROCK;
    }
}
static void boss_state_reset(void) { /* oyuncu boyuttan ayrilir ya da olurse boss yeniden uyur, cani dolar */
    if (!boss.on || boss.dead) return;
    boss.state = BS_SLEEP; boss.atk = BA_NONE; boss.phase2 = 0; boss.hp = BOSS_HP;
    boss.x = boss.cx + .5f; boss.z = boss.cz + .5f; boss.y = (float)boss.cy; boss.yaw = PI;
    boss.rise = boss.rear = boss.alert = boss.heard = boss.cool = boss.t = boss.at = 0;
    boss.light = boss.shk = boss.shake = boss.hurt = boss.vuln = boss.openM = 0;
    boss.beamOn = 0; boss.moved = 0; boss.sleepy = 0;
    boss_pillars_raw(worlds[1], 0);
}
static void boss_dim_change(void) { boss_state_reset(); }
static void boss_load_check(void) { /* kayit yuklenince: arena yoksa (eski kayit) kur; yenildi mi bak */
    boss_setup();
    if (void_done || reborn) { boss.on = 0; return; } /* karanlik dunya yikildi (VOID) ya da aydinlik dunyaya donustu: boss yok */
    if (!boss.on) return;
    u8 m = worlds[1][IDX(boss.cx, boss.cy - 1, boss.cz)];
    if (m != FRAME && m != BEDROCK) { boss_build_arena(worlds[1]); m = FRAME; }
    boss.dead = (m == BEDROCK);
    boss_pillars_raw(worlds[1], boss.dead);
}
static void gen_dark(void) {
    world = worlds[1];
    memset(world, 0, NW);
    for (int z = 0; z < WZ; z++)
        for (int x = 0; x < WX; x++) {
            float dx = (float)(x - cave.x), dz = (float)(z - cave.z), d = sqrtf(dx * dx + dz * dz);
            float k = clampf((d - 15) / 12.0f, 0, 1);
            int h = (int)(cave.y - 1 + (fbm2(x * 0.035f + 500, z * 0.035f + 500) - 0.5f) * 20 * k + 0.5f);
            h = rim_height(x, z, h); /* karanlik dunyada da kenarlarda dag */
            if (h < 3) h = 3;
            if (h > WY - 12) h = WY - 12;
            for (int y = 0; y <= h; y++) world[IDX(x, y, z)] = y == 0 ? BEDROCK : STONE;
            if (d > 16 && rnd() % 170 == 0)
                for (int y = h + 1, top = h + 2 + rnd() % 6; y <= top; y++) world[IDX(x, y, z)] = DARKROCK;
        }
    build_cave(cave.x, cave.y, cave.z, 1);
    boss_setup(); boss_build_arena(worlds[1]); /* KARA SHEERHA arenasi */
    world = worlds[0];
}
/* ---- AYDINLIK DUNYA: DUNYA CEKIRDEGI karanlik dunya portalina atilinca karanlik dunyanin (worlds[1]) yerine gecer ----
 * Hep gunduz, turkuaz deniz. Dunyanin ~%60-65'i su. Kara: (1) magara kapisinin bulundugu kuzey dag, (2) kapinin onundeki baslangic adasi,
 * (3) buyuk ada + bir dizi orta / buyuk ada. Kiyilar alan buruklugu ile dogal kivrilir: degisken genislikte kumsal + kumullar + palmiye,
 * kayalik / ucurumlu kiyilar, turkuaz kum bankalari, kum adaciklari, ic kesimde tepeler, ormanlar ve tatli su golleri, tahta iskeleler.
 * Buyuk adalarda tahta / tas merdivenli, catili koyler (ev, kuyu, yol, fener); her adada sulama kanalli bugday + havuc tarlalari.
 * Magara kapisi / portal yeryuzundekiyle AYNI yerde durur, boss arenasi yoktur. */
#define LW_LAND_PCT 0.42f    /* hedef kara orani (dag dahil): su ~%58; buyuk, dolu adalar + genis deniz */
#define LW_MAXB 80
#define LW_MAXFARMS 240
#define LW_MAXVIL 8
#define LW_BASE (SEA + 2)    /* koy / tarla zemin seviyesi */
static float lw_n[WX * WZ], lw_mt[WX * WZ];
static u8 lw_wat[WX * WZ], lw_dwf[WX * WZ], lw_dlf[WX * WZ], lw_res[WX * WZ]; /* lw_res: 1 koy, 2 tarla, 3 kapi onu, 4 dag */
static int lw_q2[WX * WZ];
typedef struct { float cx, cz, rx, rz, ca, sa; int type; } LwBlob; /* type 0 elips, 1 yarim ay (ortasi koy), 2 kuyruklu */
static LwBlob lw_b[LW_MAXB];
static int lw_nb, lw_land;
static int lw_vx[LW_MAXVIL], lw_vz[LW_MAXVIL], lw_nv;

/* kuzey dag: kapinin arkasinda yukselen genis yari elips; kapinin onunde koridor acik kalir. 0 = dag yok */
static float lw_mrx = 66.0f, lw_mrz = 34.0f; /* dag elipsinin yaricaplari */
static float lw_mtn(int x, int z) {
    float dx = (x - cave.x) / lw_mrx, dz = z / lw_mrz;
    float r = sqrtf(dx * dx + dz * dz);
    if (r > 1.3f) return 0; /* elipsin cok disinda: gurultu dagi olusturamaz */
    float d = r + (fbm2(x * 0.045f + 811, z * 0.045f + 377) - 0.5f) * 0.55f;
    float t = 1.0f - d;
    if (t <= 0) return 0;
    if (t > 1) t = 1;
    if (z > cave.z) t *= clampf((abs(x - cave.x) - 6) / 8.0f, 0, 1);
    return t;
}
/* alan buruklugu: 4 hucrelik izgarada hesaplanir, aradaki hucrelerde dogrusal ara deger (ucuz); ince gurultu hucre basina bir kez onbellege alinir */
static float lw_wgx[49 * 49], lw_wgz[49 * 49];
static signed char lw_nzc[WX * WZ]; /* -128: henuz hesaplanmadi */
static void lw_warp_init(void) {
    for (int gz = 0; gz < 49; gz++)
        for (int gx = 0; gx < 49; gx++) {
            lw_wgx[gx + 49 * gz] = (fbm2(gx * 4 * 0.032f + 23.1f, gz * 4 * 0.032f + 41.7f) - 0.5f) * 26.0f;
            lw_wgz[gx + 49 * gz] = (fbm2(gx * 4 * 0.032f + 147.3f, gz * 4 * 0.032f + 51.9f) - 0.5f) * 26.0f;
        }
    memset(lw_nzc, -128, sizeof(lw_nzc));
}
static void lw_wp(int x, int z, float *ox, float *oz) {
    int gx = x >> 2, gz = z >> 2, i0 = gx + 49 * gz;
    float fx = (x & 3) * 0.25f, fz = (z & 3) * 0.25f;
    *ox = lerp(lerp(lw_wgx[i0], lw_wgx[i0 + 1], fx), lerp(lw_wgx[i0 + 49], lw_wgx[i0 + 50], fx), fz);
    *oz = lerp(lerp(lw_wgz[i0], lw_wgz[i0 + 1], fx), lerp(lw_wgz[i0 + 49], lw_wgz[i0 + 50], fx), fz);
}
static float lw_nzv(int x, int z) {
    signed char c = lw_nzc[x + WX * z];
    if (c == -128) {
        float v = (fbm2(x * 0.07f + 31.7f, z * 0.07f + 17.3f) - 0.5f) * 0.5f + (vn2(x * 0.17f + 5.1f, z * 0.17f + 9.7f) - 0.5f) * 0.16f;
        int q = (int)(v * 300.0f);
        c = (signed char)(q < -127 ? -127 : (q > 127 ? 127 : q));
        lw_nzc[x + WX * z] = c;
    }
    return c * (1.0f / 300.0f);
}
static float lw_blobf(const LwBlob *b, int x, int z, int id) {
    /* dogal kiyi: koordinatlar genis olcekli gurultuyle oynatilir (alan buruklugu) -> koylar, burunlar, yarimadalar;
     * elips / daire gorunmez. Ince gurultu kiyiyi tirtiklandirir. Tum adalar ayni alani paylasir (birlesen adalar tutarli) */
    float ox, oz;
    lw_wp(x, z, &ox, &oz);
    float dx = x + ox - b->cx, dz = z + oz - b->cz;
    float u = (dx * b->ca + dz * b->sa) / b->rx, v = (-dx * b->sa + dz * b->ca) / b->rz;
    float nz = lw_nzv(x, z);
    float f = 1.0f - sqrtf(u * u + v * v);
    if (b->type == 1) { /* yarim ay: ic cember oyulur, +u yonune acik koy */
        float ix = u - 0.55f, inner = sqrtf(ix * ix + v * v) - 0.62f;
        if (inner < f) f = inner;
        f += 0.12f;
    } else if (b->type == 2) { /* kuyruk: ince, kivrimli, uca dogru daralan sirt */
        float tu = u - 0.55f;
        if (tu > 0 && tu < 1.9f) {
            float voff = 0.45f * sinf(tu * 2.6f), w = (0.22f + 0.18f * (1.0f - tu / 1.9f)) * clampf(15.0f / b->rz, 1.0f, 2.2f); /* kucuk adalarda da kalin */
            float ft = 1.0f - fabsf(v - voff) / w;
            if (ft > f) f = ft;
        }
    }
    return f + nz;
}
static void lw_add_blob(float cx, float cz, float rx, float rz, float ang, int type) {
    if (lw_nb >= LW_MAXB) return;
    int id = lw_nb++;
    LwBlob *b = &lw_b[id];
    b->cx = cx; b->cz = cz; b->rx = rx; b->rz = rz; b->ca = cosf(ang); b->sa = sinf(ang); b->type = type;
    float R = fmaxf(rx, rz) * (type == 2 ? 2.7f : 1.4f) + 18; /* + alan buruklugu payi */
    for (int z = (int)(cz - R); z <= (int)(cz + R); z++)
        for (int x = (int)(cx - R); x <= (int)(cx + R); x++) {
            if (x < 5 || z < 5 || x >= WX - 5 || z >= WZ - 5) continue; /* dunya kenarinda hep deniz */
            int i = x + WX * z;
            float f = lw_blobf(b, x, z, id);
            if (f > lw_n[i]) { if (lw_n[i] <= 0 && f > 0) lw_land++; lw_n[i] = f; }
        }
}
/* yeni adanin merkezi digerlerinden / dagdan yeterince uzak mi */
static int lw_far(float cx, float cz, float r, float gap) {
    float mx = (cx - cave.x) / (lw_mrx + r + gap), mz = cz / (lw_mrz + r + gap);
    if (mx * mx + mz * mz < 1.0f) return 0;
    for (int j = 0; j < lw_nb; j++) {
        float rj = fmaxf(lw_b[j].rx, lw_b[j].rz) * (lw_b[j].type == 2 ? 1.6f : 0.95f), dx = cx - lw_b[j].cx, dz = cz - lw_b[j].cz;
        float need = r * 0.95f + rj + gap;
        if (dx * dx + dz * dz < need * need) return 0;
    }
    return 1;
}
/* 3-4 chamfer mesafe alani: d = hedefe en yakin hucreye uzaklik (1/3 blok) */
static void lw_cull_specks(void) { /* cok kucuk kara parcalari (tek tas) suya doner */
    static u8 seen[WX * WZ];
    memset(seen, 0, sizeof(seen));
    for (int s = 0; s < WX * WZ; s++) {
        if (lw_wat[s] || seen[s]) continue;
        int hd = 0, tl = 0, touch = 0;
        lw_q2[tl++] = s; seen[s] = 1;
        while (hd < tl) {
            int i = lw_q2[hd++], x = i % WX, z = i / WX;
            if (lw_mt[i] > 0) touch = 1;
            if (x > 0 && !seen[i - 1] && !lw_wat[i - 1]) { seen[i - 1] = 1; lw_q2[tl++] = i - 1; }
            if (x < WX - 1 && !seen[i + 1] && !lw_wat[i + 1]) { seen[i + 1] = 1; lw_q2[tl++] = i + 1; }
            if (z > 0 && !seen[i - WX] && !lw_wat[i - WX]) { seen[i - WX] = 1; lw_q2[tl++] = i - WX; }
            if (z < WZ - 1 && !seen[i + WX] && !lw_wat[i + WX]) { seen[i + WX] = 1; lw_q2[tl++] = i + WX; }
        }
        if (tl < 14 && !touch) for (int q = 0; q < tl; q++) lw_wat[lw_q2[q]] = 1;
    }
}
/* birbirine cok yakin adalar kum seridiyle birlesir (en yakin kiyi noktalari arasi <= LW_BRIDGE blok) */
#define LW_BRIDGE 15
static void lw_bridges(void) {
    static int comp[WX * WZ], bi_[8192], bc_[8192];
    static int bx0[1024], bx1[1024], bz0[1024], bz1[1024]; /* parca basina kiyi noktalarinin sinir kutusu: uzak parcalar hic karsilastirilmaz */
    memset(comp, 0, sizeof(comp));
    int nc = 0;
    for (int s0 = 0; s0 < WX * WZ; s0++) {
        if (lw_wat[s0] || comp[s0]) continue;
        if (nc >= 1023) break;
        nc++;
        int hd = 0, tl = 0;
        lw_q2[tl++] = s0; comp[s0] = nc;
        while (hd < tl) {
            int i = lw_q2[hd++], x = i % WX, z = i / WX;
            if (x > 0 && !lw_wat[i - 1] && !comp[i - 1]) { comp[i - 1] = nc; lw_q2[tl++] = i - 1; }
            if (x < WX - 1 && !lw_wat[i + 1] && !comp[i + 1]) { comp[i + 1] = nc; lw_q2[tl++] = i + 1; }
            if (z > 0 && !lw_wat[i - WX] && !comp[i - WX]) { comp[i - WX] = nc; lw_q2[tl++] = i - WX; }
            if (z < WZ - 1 && !lw_wat[i + WX] && !comp[i + WX]) { comp[i + WX] = nc; lw_q2[tl++] = i + WX; }
        }
    }
    int nb = 0;
    for (int z = 6; z < WZ - 6; z += 2)
        for (int x = 6; x < WX - 6; x += 2) {
            int i = x + WX * z;
            if (lw_wat[i] || nb >= 8192) continue;
            if (lw_wat[i - 2] || lw_wat[i + 2] || lw_wat[i - 2 * WX] || lw_wat[i + 2 * WX]) { bi_[nb] = i; bc_[nb] = comp[i]; nb++; }
        }
    for (int c = 1; c <= nc; c++) { bx0[c] = bz0[c] = 100000; bx1[c] = bz1[c] = -100000; }
    for (int p = 0; p < nb; p++) {
        int c = bc_[p], px = bi_[p] % WX, pz = bi_[p] / WX;
        if (c < 1) continue;
        if (px < bx0[c]) bx0[c] = px; if (px > bx1[c]) bx1[c] = px;
        if (pz < bz0[c]) bz0[c] = pz; if (pz > bz1[c]) bz1[c] = pz;
    }
    for (int a = 1; a <= nc; a++)
        for (int b = a + 1; b <= nc; b++) {
            if (bx0[a] > bx1[a] || bx0[b] > bx1[b]) continue;
            if (bx0[a] - bx1[b] > LW_BRIDGE || bx0[b] - bx1[a] > LW_BRIDGE || bz0[a] - bz1[b] > LW_BRIDGE || bz0[b] - bz1[a] > LW_BRIDGE) continue;
            int best = LW_BRIDGE * LW_BRIDGE + 1, pa = -1, pb = -1;
            for (int p = 0; p < nb; p++) {
                if (bc_[p] != a) continue;
                int ax = bi_[p] % WX, az = bi_[p] / WX;
                for (int q = 0; q < nb; q++) {
                    if (bc_[q] != b) continue;
                    int dx = bi_[q] % WX - ax, dz = bi_[q] / WX - az, d = dx * dx + dz * dz;
                    if (d < best) { best = d; pa = bi_[p]; pb = bi_[q]; }
                }
            }
            if (pa < 0 || best < 4) continue;
            float x0 = (float)(pa % WX), z0 = (float)(pa / WX), x1 = (float)(pb % WX), z1 = (float)(pb / WX);
            int steps = (int)(sqrtf((float)best) * 2) + 1;
            for (int k = 0; k <= steps; k++) {
                float t = (float)k / steps;
                float cx = x0 + (x1 - x0) * t + sinf(t * 6.0f + a) * 1.2f, cz = z0 + (z1 - z0) * t + cosf(t * 5.0f + b) * 1.2f; /* hafif kivrim */
                for (int dz = -2; dz <= 2; dz++)
                    for (int dx = -2; dx <= 2; dx++) {
                        int x = (int)(cx + 0.5f) + dx, z = (int)(cz + 0.5f) + dz;
                        if (x < 5 || z < 5 || x >= WX - 5 || z >= WZ - 5) continue;
                        float ex = x - cx, ez = z - cz;
                        if (ex * ex + ez * ez > 2.6f) continue; /* ~3-4 blok genis */
                        lw_wat[x + WX * z] = 0; lw_n[x + WX * z] = 0.1f;
                    }
            }
        }
}
/* (x,z) hucresinde olmasi gereken kara yuksekligi / ustu: koy ve tarla yerlesimi icin duz alan kontrolu */
static int lw_ok_pad(int x0, int z0, int x1, int z1) {
    for (int z = z0; z <= z1; z++)
        for (int x = x0; x <= x1; x++) {
            if (x < 3 || z < 3 || x >= WX - 3 || z >= WZ - 3) return 0;
            int i = x + WX * z;
            if (lw_wat[i] || lw_res[i] || hmap[i] < SEA + 1 || hmap[i] > SEA + 4 || world[IDX(x, hmap[i], z)] != GRASS) return 0; /* kum / kaya / goletlere ev yapilmaz */
        }
    return 1;
}
static void lw_mark(int x0, int z0, int x1, int z1, u8 v) {
    for (int z = z0; z <= z1; z++)
        for (int x = x0; x <= x1; x++)
            if (x >= 0 && z >= 0 && x < WX && z < WZ) lw_res[x + WX * z] = v;
}
/* hucreyi zemin seviyesine (base) esitler: ustu temizlenir, alti toprakla dolar, yuzey cim */
static void lw_flat_cell(int x, int z, int base) {
    if (x < 0 || z < 0 || x >= WX || z >= WZ) return;
    for (int y = base + 1; y < base + 16 && y < WY; y++) world[IDX(x, y, z)] = AIR;
    int h = hmap[x + WX * z];
    for (int y = h < base ? h : base; y < base; y++) if (y > 0) world[IDX(x, y, z)] = DIRT;
    world[IDX(x, base, z)] = GRASS;
    hmap[x + WX * z] = (u8)base;
}
static void lw_flat(int x0, int z0, int x1, int z1, int base) {
    for (int z = z0; z <= z1; z++) for (int x = x0; x <= x1; x++) lw_flat_cell(x, z, base);
}
/* tarla: ortada sulama kanali, iki yaninda sulanmis tarla; bir yanda bugday, diger yanda havuc */
static void lw_farm(int fx, int fz, int rot, int flip) {
    int hw = rot ? 3 : 4, hd = rot ? 4 : 3, base = LW_BASE;
    for (int dz = -hd; dz <= hd; dz++)
        for (int dx = -hw; dx <= hw; dx++) {
            int x = fx + dx, z = fz + dz;
            lw_flat_cell(x, z, base);
            lw_res[x + WX * z] = 2;
            int chan = rot ? (dx == 0 && abs(dz) <= 3) : (dz == 0 && abs(dx) <= 3);
            if (chan) { world[IDX(x, base, z)] = WATER; continue; }
            world[IDX(x, base, z)] = FARM_WET;
            int side = rot ? (dx < 0) : (dz < 0);
            int crop = (side ^ flip) ? CARROT : WHEAT;
            u32 q = hsh(x, 9, z) % 10;
            int st = q < 8 ? 3 : (q == 8 ? 2 : 1);
            world[IDX(x, base + 1, z)] = (u8)(crop + st);
        }
}
/* ---- koy ---- */
static void lw_put(int x, int y, int z, u8 b) { if (inb(x, y, z)) world[IDX(x, y, z)] = b; }
/* gable catili ev. (x0,z0): ayak izi kosesi; ax 0: sirt x boyunca (L x D), 1: sirt z boyunca.
 * door 0/1: kapi alcak / yuksek yan duvarda (v=0 / v=D-1). Zemin y=LW_BASE (yuzey), taban tasi LW_BASE+1, ic zemin LW_BASE+2 ayakta. */
static void lw_house(int x0, int z0, int ax, int L, int D, int door) {
    const int base = LW_BASE;
#define HX(u, v) (ax ? x0 + (v) : x0 + (u))
#define HZ(u, v) (ax ? z0 + (u) : z0 + (v))
#define HPUT(u, v, y, b) lw_put(HX(u, v), (y), HZ(u, v), (b))
    int dirp = ax ? 0 : 2, dirm = ax ? 1 : 3; /* sirta dogru (+v) / (-v) bakan merdiven yonu: arka taraf +v ya da -v */
    int du = L / 2, dv = door ? D - 1 : 0;
    /* alani temizle: catinin cikintilari dahil */
    for (int v = -1; v <= D; v++)
        for (int u = -1; u <= L; u++) {
            int x = HX(u, v), z = HZ(u, v);
            for (int y = base + 1; y < base + 14 && y < WY; y++) lw_put(x, y, z, AIR);
        }
    /* taban + zemin */
    for (int v = 0; v < D; v++)
        for (int u = 0; u < L; u++) {
            int edge = u == 0 || v == 0 || u == L - 1 || v == D - 1;
            HPUT(u, v, base, COBBLE);
            HPUT(u, v, base + 1, edge ? COBBLE : PLANKS);
        }
    /* duvarlar, kose direkleri */
    for (int v = 0; v < D; v++)
        for (int u = 0; u < L; u++) {
            if (!(u == 0 || v == 0 || u == L - 1 || v == D - 1)) continue;
            int corner = (u == 0 || u == L - 1) && (v == 0 || v == D - 1);
            for (int y = base + 2; y <= base + 4; y++) HPUT(u, v, y, corner ? LOG : PLANKS);
        }
    /* pencereler (cam) */
    for (int k = 0; k < 2; k++) {
        int wu = k ? L - 2 : 1;
        for (int side = 0; side < 2; side++) {
            int wv = side ? D - 1 : 0;
            if (wu == du && wv == dv) continue;
            HPUT(wu, wv, base + 3, GLASS);
        }
    }
    if (L >= 6) { HPUT(du, door ? 0 : D - 1, base + 3, GLASS); }
    HPUT(0, D / 2, base + 3, GLASS); HPUT(L - 1, D / 2, base + 3, GLASS);
    /* kapi (kapali; disa dogru) ve onundeki basamak (merdiven) */
    int ddir = door ? (ax ? 1 : 3) : (ax ? 0 : 2);
    HPUT(du, dv, base + 2, DOOR + ddir);
    HPUT(du, dv, base + 3, DOOR + 8 + ddir);
    int sv = door ? D : -1;
    HPUT(du, sv, base + 1, stair_id(0, door ? dirm : dirp)); /* arka taraf kapiya bakar: yukari yurunur */
    /* ic esyalar: yatak ve calisma masasi, kapinin karsisinda */
    int vb = door ? 1 : D - 2;
    if (L >= 5) {
        int bd = ax ? 2 : 0; /* ayak ucundan bas ucuna: +u */
        HPUT(1, vb, base + 2, BED + bd); HPUT(2, vb, base + 2, BED + 4 + bd);
        HPUT(L - 2, vb, base + 2, WORKBENCH);
    }
    /* tavan + cati: her kat yarim blok iceri; en altta carpik saçak */
    for (int v = 0; v < D; v++) for (int u = 0; u < L; u++) HPUT(u, v, base + 5, PLANKS);
    for (int i = 0; ; i++) {
        int vn = -1 + i, vs = D - i, y = base + 5 + i;
        if (vn > vs) break;
        if (vn == vs) { for (int u = -1; u <= L; u++) HPUT(u, vn, y, PLANKS); break; }
        for (int u = -1; u <= L; u++) { HPUT(u, vn, y, stair_id(0, dirp)); HPUT(u, vs, y, stair_id(0, dirm)); }
        if (i >= 1) for (int v = vn + 1; v <= vs - 1; v++) { HPUT(0, v, y, PLANKS); HPUT(L - 1, v, y, PLANKS); }
    }
#undef HPUT
#undef HZ
#undef HX
}
/* kuyu: 3x3 tas kenarli, ortasinda su; dort direk ve merdivenli cati */
static void lw_well(int cx, int cz) {
    const int base = LW_BASE;
    for (int dz = -1; dz <= 1; dz++)
        for (int dx = -1; dx <= 1; dx++) {
            int x = cx + dx, z = cz + dz;
            for (int y = base + 1; y < base + 8; y++) lw_put(x, y, z, AIR);
            lw_put(x, base, z, (dx == 0 && dz == 0) ? WATER : COBBLE);
            if (dx && dz) for (int y = base + 1; y <= base + 3; y++) lw_put(x, y, z, LOG);
        }
    for (int dz = -1; dz <= 1; dz++)
        for (int dx = -1; dx <= 1; dx++) {
            u8 b = PLANKS;
            if (dx == 0 && dz == -1) b = stair_id(0, 2);       /* kuzey kenar: arka taraf +z (merkez) */
            else if (dx == 0 && dz == 1) b = stair_id(0, 3);
            else if (dz == 0 && dx == -1) b = stair_id(0, 0);
            else if (dz == 0 && dx == 1) b = stair_id(0, 1);
            lw_put(cx + dx, base + 4, cz + dz, b);
        }
}
static void lw_road_cell(int x, int z) {
    if (x < 1 || z < 1 || x >= WX - 1 || z >= WZ - 1) return;
    int i = x + WX * z;
    if (lw_wat[i] || hmap[i] < SEA + 1 || hmap[i] > SEA + 4 || (lw_res[i] && lw_res[i] != 1)) return;
    lw_flat_cell(x, z, LW_BASE);
    world[IDX(x, LW_BASE, z)] = (hsh(x, 5, z) % 5 == 0) ? COBBLE : GRAVEL;
    lw_res[i] = 1;
}
typedef struct { int x0, z0, ax, L, D, door; } LwHouse;
static LwHouse lw_hs[6];
static int lw_nhs;
/* koy plani: merkez (cx,cz); ana yolun iki yaninda uc'er ev yeri. Sigan evleri lw_hs'e yazar, sayisini verir (rnd kullanir) */
static int lw_village_plan(int cx, int cz) {
    static const signed char SL[6][3] = {{-9,-7,1}, {0,-7,1}, {9,-7,1}, {-9,7,0}, {0,7,0}, {9,7,0}}; /* x, z, kapi: 1 = guney (yuksek v) duvarda, 0 = kuzey duvarda; hep yola bakar */
    lw_nhs = 0;
    for (int k = 0; k < 6; k++) {
        int L = 5 + (int)(rnd() % 3), D = (rnd() & 1) ? 5 : 7;
        int x0 = cx + SL[k][0] - L / 2, z0 = cz + SL[k][1] - D / 2;
        if (!lw_ok_pad(x0 - 2, z0 - 2, x0 + L + 1, z0 + D + 1)) continue;
        LwHouse *h = &lw_hs[lw_nhs++];
        h->x0 = x0; h->z0 = z0; h->ax = 0; h->L = L; h->D = D; h->door = SL[k][2];
        lw_mark(x0 - 2, z0 - 2, x0 + L + 1, z0 + D + 1, 9); /* gecici: sonraki evler cakismasin */
    }
    for (int k = 0; k < lw_nhs; k++) lw_mark(lw_hs[k].x0 - 2, lw_hs[k].z0 - 2, lw_hs[k].x0 + lw_hs[k].L + 1, lw_hs[k].z0 + lw_hs[k].D + 1, 0);
    return lw_nhs;
}
static void lw_village_build(int cx, int cz) {
    for (int k = 0; k < lw_nhs; k++) /* once tum evlerin zemini duzlenir (komsu cati cikintilari silinmesin) */
        lw_flat(lw_hs[k].x0 - 2, lw_hs[k].z0 - 2, lw_hs[k].x0 + lw_hs[k].L + 1, lw_hs[k].z0 + lw_hs[k].D + 1, LW_BASE);
    for (int k = 0; k < lw_nhs; k++) {
        lw_house(lw_hs[k].x0, lw_hs[k].z0, lw_hs[k].ax, lw_hs[k].L, lw_hs[k].D, lw_hs[k].door);
        lw_mark(lw_hs[k].x0 - 2, lw_hs[k].z0 - 2, lw_hs[k].x0 + lw_hs[k].L + 1, lw_hs[k].z0 + lw_hs[k].D + 1, 1);
    }
    /* ana yol (3 serit) ve meydan */
    for (int x = cx - 14; x <= cx + 14; x++) for (int z = cz - 1; z <= cz + 1; z++) lw_road_cell(x, z);
    for (int x = cx - 3; x <= cx + 3; x++) for (int z = cz - 2; z <= cz + 2; z++) lw_road_cell(x, z);
    for (int k = 0; k < lw_nhs; k++) { /* basamaktan yola baglanti yolu */
        int px = lw_hs[k].x0 + lw_hs[k].L / 2;
        int zs = lw_hs[k].door ? lw_hs[k].z0 + lw_hs[k].D + 1 : lw_hs[k].z0 - 2;
        int za = zs < cz ? zs : cz, zb = zs < cz ? cz : zs;
        for (int z = za; z <= zb; z++) lw_road_cell(px, z);
    }
    lw_well(cx, cz);
    for (int s = 0; s < 4; s++) { /* meydan fenerleri */
        int fx = cx + ((s & 1) ? 3 : -3), fz = cz + ((s & 2) ? 2 : -2);
        lw_put(fx, LW_BASE + 1, fz, LOG); lw_put(fx, LW_BASE + 2, fz, LOG); lw_put(fx, LW_BASE + 3, fz, GLOW);
    }
    lw_mark(cx - 14, cz - 2, cx + 14, cz + 2, 1);
}
/* kuzey dag: dogal yukselti, kapi cevresi kaya; tepe karli */
static void lw_raise_mountain(void) {
    for (int z = 0; z < WZ; z++)
        for (int x = 0; x < WX; x++) {
            int i = x + WX * z;
            float t = lw_mt[i];
            if (t <= 0) continue;
            lw_res[i] = 4;
            int h = hmap[i];
            float s = t * t * (3 - 2 * t);
            float hp = 42 + fbm2(x * 0.06f + 300, z * 0.06f + 300) * 14;
            int top = h + (int)(fmaxf(0, hp - h) * s + 0.5f);
            if (top > WY - 4) top = WY - 4;
            if (top <= h) continue;
            int near_cave = abs(x - cave.x) <= 12 && z <= cave.z + 1; /* kapi yamaciyla ayni kaya */
            for (int y = h; y <= top; y++) {
                u8 b = STONE;
                if (near_cave) b = vn3(x * 0.37f, y * 0.45f, z * 0.37f) > 0.66f ? DARKROCK : ROCK;
                else if (y == top) b = top > 44 ? SNOW : (top > SEA + 9 ? STONE : GRASS);
                else if (y >= top - 2 && top <= SEA + 9) b = DIRT;
                world[IDX(x, y, z)] = b;
            }
            hmap[i] = (u8)top;
        }
}
/* ---- aydinlik dunya: dogal kiyilar, plajlar, kayaliklar, kum bankalari, kum adaciklari, goller, iskeleler, palmiyeler ---- */
/* kayalik kiyi bolgeleri: kumsal yok, kiyi diktir ve su hizla derinlesir */
static int lw_rocky(int x, int z) { return fbm2(x * 0.045f + 5000, z * 0.045f + 5000) > 0.635f; }
/* (x,z) sutununun yuksekligi ve ust blogu: kara (kumsal / kayalik / cim / tepe / gol) ve deniz tabani (sig raf, kum bankasi, adacik, derin deniz) */
static void lw_col(int x, int z, int i, int *oh, u8 *otop) {
    int h;
    u8 top;
    if (!lw_wat[i]) {
        float dw = DFLT(lw_dwf[i]);
        int rocky = dw <= 16.0f && lw_rocky(x, z); /* gurultuler yalnizca gerektigi yerde hesaplanir */
        float hv = 0;
        if (dw > 6.0f) {
            float hill = fbm2(x * 0.028f + 1100, z * 0.028f + 1100);
            hv = clampf((hill - 0.54f) / 0.2f, 0, 1); hv = hv * hv * (3 - 2 * hv);
        }
        float g = clampf((dw - 6.0f) / 14.0f, 0, 1);                       /* tepeler kiyidan uzakta baslar */
        int inland = SEA + 2 + (int)(hv * g * 7.0f + 0.5f);                /* duz cayirlar + yumusak tepeler */
        h = inland; top = GRASS;
        if (rocky) { /* kayalik kiyi: dik yukselen kaya, ice dogru yumusakca cayira iner */
            float rise = SEA + 1 + fminf(dw, 6.0f) * 0.75f;
            float k = clampf((dw - 6.0f) / 10.0f, 0, 1); k = k * k * (3 - 2 * k);
            h = (int)(rise + ((float)inland - rise) * k + 0.5f);
            top = dw <= 4.5f ? (dw <= 1.7f ? GRAVEL : STONE) : GRASS;
            if (top == GRASS && dw < 8.0f && hf(x, 3, z) < 0.3f) top = STONE; /* serpilmis kayalar */
        } else if (dw <= 7.5f) {
            float bw = clampf(2.5f + (fbm2(x * 0.06f + 6000, z * 0.06f + 6000) - 0.35f) * 11.0f, 1.8f, 7.5f); /* kumsal genisligi kiyi boyunca degisir */
            if (dw <= bw) { /* kumsal: sudan yavasca yukselir, arkada kumullar */
                h = SEA + 1 + (dw > 2.2f ? 1 : 0);
                if (dw > 3.0f && fbm2(x * 0.09f + 6500, z * 0.09f + 6500) > 0.62f) h++;
                top = SAND;
            }
        } else if (dw > 11.0f && hv < 0.05f) { /* ic kesimde kucuk tatli su golleri, kum kenarli */
            float p = fbm2(x * 0.05f + 7000, z * 0.05f + 7000);
            if (p > 0.70f) { h = SEA - 2; top = SAND; }
            else if (p > 0.675f) { h = SEA - 1; top = SAND; }
            else if (p > 0.655f) { h = SEA + 1; top = SAND; }
        }
        if (h >= SEA + 8 && top == GRASS && hf(x, 4, z) < 0.5f) top = STONE; /* yuksek tepelerde acik kaya */
    } else {
        float dl = DFLT(lw_dlf[i]);
        int rocky = lw_rocky(x, z);
        float depth = 1.0f;
        if (dl >= 1.5f) depth = 1.0f + (rocky ? 2.3f : 1.45f) * sqrtf(dl - 1.0f) + (fbm2(x * 0.06f + 11, z * 0.06f + 5) - 0.5f) * 2.4f;
        if (depth < 1.0f) depth = 1.0f;
        if (depth > 14.0f) depth = 14.0f;                                   /* acik denizde ~14 blok derinlik */
        int d = (int)(depth + 0.5f);
        h = SEA - d; top = SAND;
        if (!rocky && dl > 3.0f && dl < 24.0f) {
            float shoal = fbm2(x * 0.06f + 9000, z * 0.06f + 9000);
            if (shoal > 0.64f) {                                            /* turkuaz kum bankalari */
                int sd = 1 + (int)((0.74f - shoal) * 14.0f);
                if (sd < 1) sd = 1;
                if (sd < d) { d = sd; h = SEA - d; }
            }
            if (dl > 4.0f && dl < 20.0f && shoal > 0.755f) { h = SEA + 1; top = SAND; } /* kum adaciklari */
        }
        if (d >= 5 && h < SEA && vn2(x * 0.13f + 91, z * 0.13f + 91) > 0.7f) top = GRAVEL;
    }
    *oh = h; *otop = top;
}
static void lw_putair(int x, int y, int z, u8 b) { if (inb(x, y, z) && world[IDX(x, y, z)] == AIR) world[IDX(x, y, z)] = b; }
/* palmiye: hafif egri govde, ustte yildiz seklinde sarkan yapraklar */
static void lw_palm(int x, int h, int z) {
    int th = 5 + (int)(rnd() % 3), lx = 0, lz = 0, r = (int)(rnd() % 4);
    if (r == 0) lx = 1; else if (r == 1) lx = -1; else if (r == 2) lz = 1; else lz = -1;
    if (h + th + 3 >= WY || x < 5 || z < 5 || x >= WX - 5 || z >= WZ - 5) return;
    int tx = x, tz = z;
    for (int k = 1; k <= th; k++) {
        if (k == th / 2 + 1 || k == th - 1) { tx += lx; tz += lz; }
        lw_put(tx, h + k, tz, LOG);
    }
    int ty = h + th;
    lw_putair(tx, ty + 1, tz, LEAVES);
    for (int d = 1; d <= 3; d++) {
        int yy = d >= 3 ? ty : ty + 1; /* uclar sarkar */
        lw_putair(tx + d, yy, tz, LEAVES); lw_putair(tx - d, yy, tz, LEAVES);
        lw_putair(tx, yy, tz + d, LEAVES); lw_putair(tx, yy, tz - d, LEAVES);
    }
    for (int sx = -1; sx <= 1; sx += 2)
        for (int sz = -1; sz <= 1; sz += 2) { lw_putair(tx + sx, ty + 1, tz + sz, LEAVES); lw_putair(tx + 2 * sx, ty, tz + 2 * sz, LEAVES); }
}
/* iskele: kumsaldan denize uzanan tahta yol, direkler ve ucunda fener. (sx,sz) kiyi kumsal hucresi, (dx,dz) denize dogru eksen yonu.
 * Denize uygun degilse 0 verir, yaparsa 1 */
static int lw_dock(int sx, int sz, int dx, int dz) {
    int len = 9 + (int)(rnd() % 4), px = dz, pz = dx; /* px,pz: yan yon */
    for (int k = 1; k <= len + 2; k++)
        for (int l = -2; l <= 2; l++) {
            int x = sx + dx * k + px * l, z = sz + dz * k + pz * l;
            if (x < 8 || z < RIM_W + 8 || x >= WX - 8 || z >= WZ - 8) return 0;
            int i = x + WX * z;
            if (!lw_wat[i] || lw_res[i] || hmap[i] > SEA - 1) return 0;
        }
    for (int k = 0; k <= len; k++) {
        int wide = k >= len - 1 ? 2 : 1; /* uc platform daha genis */
        for (int l = -wide; l <= wide; l++) {
            int x = sx + dx * k + px * l, z = sz + dz * k + pz * l;
            if (k == 0 && l != 0 && lw_res[x + WX * z]) continue;
            for (int y = SEA + 2; y <= SEA + 4; y++) lw_put(x, y, z, AIR);
            lw_put(x, SEA + 1, z, PLANKS);
            lw_res[x + WX * z] = 5;
            if (k > 0 && (k % 3 == 0 || k == len) && (l == -wide || l == wide)) { /* direkler denizin dibine iner */
                for (int y = hmap[x + WX * z] + 1; y <= SEA; y++) lw_put(x, y, z, LOG);
                lw_put(x, SEA + 2, z, LOG);
            }
        }
    }
    lw_put(sx + dx * len + px * 2, SEA + 3, sz + dz * len + pz * 2, GLOW);  /* uc fenerler */
    lw_put(sx + dx * len - px * 2, SEA + 3, sz + dz * len - pz * 2, GLOW);
    return 1;
}
/* ---- KURUCU BABA heykeli: adanin ortasinda tas meydan + kitap kaidesi (heykel modeli kodla cizilir) ---- */
static void lw_fill(int x0, int y0, int z0, int x1, int y1, int z1, u8 b) {
    for (int y = y0; y <= y1; y++) for (int z = z0; z <= z1; z++) for (int x = x0; x <= x1; x++) lw_put(x, y, z, b);
}
/* heykel + onundeki meydan icin duz, kuru, bos yer arar (ada merkezinden disa dogru) */
static int lw_statue_site(const LwBlob *B, int *ox, int *oz) {
    int cx0 = (int)B->cx, cz0 = (int)B->cz;
    for (int r = 0; r <= 16; r++)
        for (int dz = -r; dz <= r; dz++)
            for (int dx = -r; dx <= r; dx++) {
                if (abs(dx) != r && abs(dz) != r) continue;
                int cx = cx0 + dx, cz = cz0 + dz, ok = 1;
                if (cx < 10 || cx >= WX - 10 || cz < RIM_W + 12 || cz >= WZ - 10) continue;
                for (int z = cz - 8; z <= cz + 5 && ok; z++)
                    for (int x = cx - 5; x <= cx + 5; x++) {
                        int i = x + WX * z;
                        if (lw_wat[i] || lw_res[i] || DFLT(lw_dwf[i]) < 4.0f || hmap[i] < SEA + 1 || hmap[i] > SEA + 4) { ok = 0; break; }
                    }
                if (ok) { *ox = cx; *oz = cz; return 1; }
            }
    return 0;
}
/* meydan + kitap kaidesi (GOLDB uzerinde, altinda SBRICK). Heykel kuzeye (-z) bakar, kaidenin 5 blok arkasindadir */
static void lw_statue_build(int cx, int cz) {
    int g = LW_BASE;
    for (int z = cz - 8; z <= cz + 5; z++)
        for (int x = cx - 5; x <= cx + 5; x++) { lw_flat_cell(x, z, g); lw_res[x + WX * z] = 6; }
    for (int z = cz - 7; z <= cz + 3; z++)
        for (int x = cx - 4; x <= cx + 4; x++) {
            int edge = x == cx - 4 || x == cx + 4 || z == cz - 7 || z == cz + 3;
            lw_put(x, g, z, edge ? COBBLE : SBRICK);
        }
    /* heykelin kendisi blok degil: calisma zamaninda kodla cizilen model (merkez: cx+.5, cz+.5) */
    lw_put(cx, g + 1, cz - 5, GOLDB);                                    /* kitap kaidesi: altin blok, altinda tas tugla meydan */
    for (int sx = -1; sx <= 1; sx += 2)
        for (int sz = 0; sz < 2; sz++) { /* meydanin dort kosesinde fener */
            int x = cx + sx * 4, z = sz ? cz + 3 : cz - 7;
            lw_put(x, g + 1, z, COBBLE); lw_put(x, g + 2, z, GLOW);
        }
}
static void gen_light(void) {
    u32 keep_rng = rngs;
    u8 *keepw = world;
    world = worlds[1];
    memset(world, 0, NW);
    rngs ^= 0x7F4A7C15u;
    memset(lw_res, 0, sizeof(lw_res));
    lw_nb = 0; lw_land = 0; lw_nv = 0;
    lw_warp_init();
    lw_mrx = (cave.x > 40 && cave.x < WX - 41) ? 66.0f : 82.0f; lw_mrz = 34.0f; /* kose kapisinda dag duvara dayanir: daha genis */
    /* 1) kara / su maskesi: dag + baslangic adasi + buyuk ada + orta boy adalar. Kiyilar alan buruklugu ile dogal kivrilir */
    for (int z = 0; z < WZ; z++)
        for (int x = 0; x < WX; x++) {
            int i = x + WX * z;
            float t = lw_mtn(x, z);
            lw_mt[i] = t;
            lw_n[i] = t > 0 ? 0.3f + t : -1.0f;
            if (t > 0) lw_land++;
        }
    lw_add_blob(clampf((float)cave.x, 32.0f, (float)(WX - 33)), cave.z + 28.0f, 27.0f, 20.0f, 0.0f, 0); /* kapinin onundeki baslangic adasi */
    /* tek BUYUK ada: uzun, kivrimli; koyler burada. Sigmazsa daha kucuk denenir (koyler hep bu adada kurulur) */
    int nbig = 0;
    for (int sc = 0; sc < 3 && nbig < 1; sc++) {
        float scl = sc == 0 ? 1.0f : (sc == 1 ? 0.82f : 0.66f);
        for (int t = 0; t < 12000 && nbig < 1; t++) {
            float rx = (36 + rndf() * 6) * scl, rz = (22 + rndf() * 5) * (sc == 2 ? 0.85f : 1.0f), ang = 0;
            float cx = 40 + rndf() * (WX - 80), cz = 100 + rndf() * (WZ - 130); /* baslangic adasindan uzak, guneyde */
            ang = atan2f(cz - cave.z, cx - cave.x) + (rndf() - 0.5f) * 0.9f; /* kuyruk baslangic adasindan uzaga uzanir */
            float tx = cx + cosf(ang) * rx * 2.3f, tz2 = cz + sinf(ang) * rx * 2.3f;
            if (tx < 12 || tx > WX - 12 || tz2 < 12 || tz2 > WZ - 12) continue;
            if (!lw_far(cx, cz, rx * 1.2f, 10)) continue;
            lw_add_blob(cx, cz, rx, rz, ang, 2);
            nbig++;
        }
    }
    /* geri kalan adalar: orta ve buyuk boy, aralarinda genis deniz */
    for (int t = 0; t < 20000 && lw_land < (int)(WX * WZ * LW_LAND_PCT); t++) {
        float rx = 13 + rndf() * 11, rz = 10 + rndf() * 8;
        int type = (int)(rnd() % 20); type = type < 11 ? 0 : (type < 14 ? 1 : 2); /* %55 oval, %15 koylu, %30 yarimadali */
        if (type == 1) { rx = 15 + rndf() * 7; rz = rx * (0.9f + rndf() * 0.2f); }
        float cx = 14 + rndf() * (WX - 28), cz = 12 + rndf() * (WZ - 26);
        float rr = fmaxf(rx, rz) * (type == 2 ? 1.9f : 1.0f);
        if (!lw_far(cx, cz, rr, 7)) continue;
        lw_add_blob(cx, cz, rx, rz, rndf() * 2 * PI, type);
    }
    for (int i = 0; i < WX * WZ; i++) lw_wat[i] = lw_n[i] <= 0;
    lw_cull_specks();
    lw_bridges();
    dist_field_m(lw_wat, lw_dwf, 1); /* karada: suya uzaklik */
    dist_field_m(lw_wat, lw_dlf, 0); /* suda: karaya uzaklik */
    /* 2) blok blok arazi: kumsal / kayalik / cayir / tepe / gol ve deniz tabani */
    for (int z = 0; z < WZ; z++)
        for (int x = 0; x < WX; x++) {
            int i = x + WX * z, h;
            u8 top;
            lw_col(x, z, i, &h, &top);
            if (h < 3) h = 3;
            if (h > WY - 4) h = WY - 4;
            hmap[i] = (u8)h;
            for (int y = 0; y <= h; y++) {
                u8 b;
                if (y == 0) b = BEDROCK;
                else if (y < h - 3) b = STONE;
                else if (y < h) b = top == GRASS ? DIRT : top;
                else b = top;
                world[IDX(x, y, z)] = b;
            }
            for (int y = h + 1; y <= SEA; y++) world[IDX(x, y, z)] = WATER;
        }
    /* cevherler: her tas hucresine zar atmak yerine rastgele noktalar secilir (ayni yogunluk, ~10 kat az hesap) */
    for (int n = 0; n < 20000; n++) {
        int x = (int)(rnd() % WX), z = (int)(rnd() % WZ), y = 1 + (int)(rnd() % 31);
        if (world[IDX(x, y, z)] != STONE) continue;
        world[IDX(x, y, z)] = (y < 30 && (rnd() % 3) == 0) ? IRON : COAL;
    }
    /* 3) kapinin onu, kuzey dag, magara portali (yeryuzundekinin tam karsiligi) */
    grade_plaza();
    lw_raise_mountain();
    build_cave(cave.x, cave.y, cave.z, 1);
    for (int z = cave.z - 8; z <= cave.z + 24; z++)
        for (int x = cave.x - 14; x <= cave.x + 14; x++)
            if (x >= 0 && z >= 0 && x < WX && z < WZ && !lw_res[x + WX * z]) lw_res[x + WX * z] = 3; /* kapi onu acik kalir: koy / tarla / agac yok */
    /* 4) koyler: yalnizca buyuk adada, birbirinden uzak birkac mahalle */
    if (nbig) {
        const LwBlob *B = &lw_b[1];
        for (int k = 0; k < 6 && lw_nv < LW_MAXVIL; k++) {
            LwHouse best[6]; int bestn = 0, bx = 0, bz = 0;
            for (int t = 0; t < 1500; t++) {
                float u = (rndf() * 2 - 1) * B->rx * 0.85f, v = (rndf() * 2 - 1) * B->rz * 0.7f;
                int cx = (int)(B->cx + u * B->ca - v * B->sa), cz = (int)(B->cz + u * B->sa + v * B->ca);
                if (cx < 16 || cz < 12 || cx >= WX - 16 || cz >= WZ - 12) continue;
                int i = cx + WX * cz;
                if (lw_wat[i] || lw_res[i] || DFLT(lw_dwf[i]) < (lw_nv ? 6.0f : 4.0f)) continue; /* ilk koy icin biraz daha esnek */
                int far = 1;
                for (int q = 0; q < lw_nv; q++) { int dx = cx - lw_vx[q], dz = cz - lw_vz[q]; if (dx * dx + dz * dz < 27 * 27) far = 0; }
                if (!far) continue;
                int n = lw_village_plan(cx, cz);
                if (n > bestn) { bestn = n; bx = cx; bz = cz; memcpy(best, lw_hs, sizeof(best)); }
            }
            if (bestn < 3) continue;
            memcpy(lw_hs, best, sizeof(best)); lw_nhs = bestn;
            lw_village_build(bx, bz);
            lw_vx[lw_nv] = bx; lw_vz[lw_nv] = bz; lw_nv++;
        }
    }
    /* 4b) KURUCU BABA heykeli: baslangic adasinin ortasinda (olmazsa siradaki adada) */
    {
        int sx = 0, sz = 0, found = 0;
        for (int b = 0; b < lw_nb && !found; b++) if (lw_statue_site(&lw_b[b], &sx, &sz)) found = 1;
        if (found) lw_statue_build(sx, sz);
    }
    /* 5) tarlalar: koylerin cevresinde sik, baska yerde dogal yamalar halinde. Yalnizca duz cimli kara (kiyi seridi / tepe / gol haric).
     * Her 9 satirda bir su kanali; bugday ve havuc 6x9'luk parcalar halinde donusumlu. */
    static u8 fld[WX * WZ];
    memset(fld, 0, sizeof(fld));
    for (int z = 3; z < WZ - 3; z++)
        for (int x = 3; x < WX - 3; x++) {
            int i = x + WX * z;
            if (lw_wat[i] || lw_res[i] || hmap[i] < SEA + 1 || hmap[i] > SEA + 4 || DFLT(lw_dwf[i]) < 2.5f) continue;
            if (world[IDX(x, hmap[i], z)] != GRASS) continue;
            int near_v = 0;
            for (int q = 0; q < lw_nv; q++) { int dx = x - lw_vx[q], dz = z - lw_vz[q]; if (dx * dx + dz * dz < 34 * 34) near_v = 1; }
            if (fbm2(x * 0.035f + 3000, z * 0.035f + 3000) < (near_v ? 0.44f : 0.57f)) continue;
            fld[i] = 1;
        }
    for (int z = 3; z < WZ - 3; z++) /* kucuk tek hucrelik girintiler tarla olmasin */
        for (int x = 3; x < WX - 3; x++) {
            int i = x + WX * z;
            if (!fld[i]) continue;
            int n = fld[i - 1] + fld[i + 1] + fld[i - WX] + fld[i + WX];
            if (n < 2) fld[i] = 2; /* 2: yok say */
        }
    for (int i = 0; i < WX * WZ; i++) if (fld[i] == 2) fld[i] = 0;
    for (int z = 3; z < WZ - 3; z++)
        for (int x = 3; x < WX - 3; x++) {
            int i = x + WX * z;
            if (!fld[i]) continue;
            lw_flat_cell(x, z, LW_BASE);
            lw_res[i] = 2;
            int chan = (z % 9 == 4) && fld[i - 1] && fld[i + 1] && fld[i - WX] && fld[i + WX] && fld[i - WX - 1] && fld[i + WX + 1];
            if (chan) { world[IDX(x, LW_BASE, z)] = WATER; continue; }
            world[IDX(x, LW_BASE, z)] = FARM_WET;
            int crop = (((x / 6) + (z / 9)) & 1) ? CARROT : WHEAT;
            u32 q = hsh(x, 9, z) % 10;
            int st = q < 8 ? 3 : (q == 8 ? 2 : 1);
            world[IDX(x, LW_BASE + 1, z)] = (u8)(crop + st);
        }
    /* 6) iskeleler: kumsallardan denize uzanan tahta yollar (birbirinden uzak, en cok 8) */
    {
        int dxs[8], dzs[8], nd = 0;
        static const signed char DR[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        for (int t = 0; t < 12000 && nd < 8; t++) {
            int x = 10 + (int)(rnd() % (WX - 20)), z = RIM_W + 10 + (int)(rnd() % (WZ - RIM_W - 20));
            int i = x + WX * z;
            if (lw_wat[i] || lw_res[i] || DFLT(lw_dwf[i]) > 1.2f || world[IDX(x, hmap[i], z)] != SAND || hmap[i] != SEA + 1) continue;
            int far = 1;
            for (int q = 0; q < nd; q++) { int ex = x - dxs[q], ez = z - dzs[q]; if (ex * ex + ez * ez < 30 * 30) far = 0; }
            if (!far) continue;
            int d0 = (int)(rnd() % 4);
            for (int k = 0; k < 4; k++) {
                int d = (d0 + k) & 3;
                if (lw_dock(x, z, DR[d][0], DR[d][1])) { dxs[nd] = x; dzs[nd] = z; nd++; break; }
            }
        }
    }
    /* 7) agaclar: ormanlik bolgeler sik, cayirlar seyrek; kumsallarda palmiye */
    for (int z = 3; z < WZ - 3; z++)
        for (int x = 3; x < WX - 3; x++) {
            int i = x + WX * z, h = hmap[i];
            float fo = fbm2(x * 0.04f + 2000, z * 0.04f + 2000);
            u32 dens = fo > 0.58f ? 22 : (fo > 0.5f ? 70 : 170);
            if (lw_res[i] || world[IDX(x, h, z)] != GRASS || rnd() % dens != 0) continue;
            if (lw_res[i - 3] || lw_res[i + 3] || lw_res[i - 3 * WX] || lw_res[i + 3 * WX]) continue;
            int th = 4 + (int)(rnd() % 3);
            if (h + th + 2 >= WY) continue;
            for (int dy = th - 2; dy <= th + 1; dy++) {
                int r = dy >= th ? 1 : 2;
                for (int dz = -r; dz <= r; dz++)
                    for (int dx = -r; dx <= r; dx++) {
                        if (r == 2 && abs(dx) == 2 && abs(dz) == 2 && (rnd() & 1)) continue;
                        if (world[IDX(x + dx, h + dy, z + dz)] == AIR) world[IDX(x + dx, h + dy, z + dz)] = LEAVES;
                    }
            }
            for (int dy = 1; dy <= th; dy++) world[IDX(x, h + dy, z)] = LOG;
        }
    for (int z = 6; z < WZ - 6; z++)
        for (int x = 6; x < WX - 6; x++) {
            int i = x + WX * z, h = hmap[i];
            if (lw_wat[i] || lw_res[i] || h > SEA + 3 || world[IDX(x, h, z)] != SAND || world[IDX(x, h + 1, z)] != AIR) continue;
            float dw = DFLT(lw_dwf[i]);
            u32 q = rnd() % 1000;
            if (dw >= 2.2f && dw <= 8.0f && q < 11) lw_palm(x, h, z);                                  /* palmiye */
            else if (dw >= 1.5f && q >= 11 && q < 15) { world[IDX(x, h + 1, z)] = COBBLE; if (q == 11) lw_putair(x, h + 2, z, COBBLE); } /* kumsal kayalari */
            else if (h >= SEA + 2 && q >= 900 && q < 940) world[IDX(x, h + 1, z)] = TALLGRASS;          /* kumul otlari */
        }
    /* 8) cim ve cicekler: ormanlarda daha gur */
    for (int z = 1; z < WZ - 1; z++)
        for (int x = 1; x < WX - 1; x++) {
            int h = hmap[x + WX * z];
            if (h >= WY - 5 || world[IDX(x, h, z)] != GRASS || world[IDX(x, h + 1, z)] != AIR) continue;
            u32 q = rnd() % 100;
            u32 lush = fbm2(x * 0.04f + 2000, z * 0.04f + 2000) > 0.55f ? 14u : 6u;
            if (q < lush) world[IDX(x, h + 1, z)] = TALLGRASS;
            else if (q >= 98) world[IDX(x, h + 1, z)] = (vn2(x * 0.05f, z * 0.05f) > 0.5f) ? ROSE : DANDY;
        }
    world = keepw;
    rngs = keep_rng ^ (u32)time(NULL);
    for (int z = 0; z < WZ; z++) for (int x = 0; x < WX; x++) update_top(x, z); /* ust yukseklik tablosu yeryuzune geri doner */
}

/* ---- Zigher boyutu: kirmizi, acik tavanli netherrack diyari; ortada donus portali ---- */
#define ZIG_X (WX / 2)
#define ZIG_Z (WZ / 2)
#define ZIG_Y 24    /* portalin onunde durulan seviye */
#define ZIG_LAVA 16 /* magma golu seviyesi */
static void gen_zigher(void) {
    world = worlds[2];
    memset(world, 0, NW);
    for (int z = 0; z < WZ; z++)
        for (int x = 0; x < WX; x++) {
            float dx = (float)(x - ZIG_X), dz = (float)(z - ZIG_Z), d = sqrtf(dx * dx + dz * dz);
            float n = fbm2(x * 0.03f + 700, z * 0.03f + 700), r2 = fbm2(x * 0.09f + 60, z * 0.09f + 60);
            int h = (int)(ZIG_Y - 4 + (n - 0.5f) * 30 + (r2 - 0.5f) * 6 + 0.5f);
            float k = clampf((d - 9) / 12.0f, 0, 1);
            h = (int)((ZIG_Y - 1) * (1 - k) + h * k + 0.5f);
            if (h < 5) h = 5;
            if (h > WY - 14) h = WY - 14;
            for (int y = 0; y <= h; y++) world[IDX(x, y, z)] = y == 0 ? BEDROCK : ((d > 10 && y > 1 && y < h - 1 && hsh(x, y, z) % 90 == 0) ? OBSID : NETHER);
            if (d > 10) {
                u32 q = hsh(x, h, z) % 100;
                if (vn3(x * 0.11f, h * 0.2f, z * 0.11f) > 0.68f) world[IDX(x, h, z)] = DARKROCK;
                else if (q == 0) world[IDX(x, h, z)] = GOLDB;
                else if (q < 3) world[IDX(x, h, z)] = MAGMA;
            }
            for (int y = h + 1; y <= ZIG_LAVA; y++) world[IDX(x, y, z)] = LAVA; /* lav golleri */
            if (d > 14 && h > ZIG_LAVA) {
                if (rnd() % 120 == 0) { /* obsidyen sivri kayalar */
                    for (int y = h + 1, top = h + 3 + rnd() % 6; y <= top && y < WY - 2; y++) world[IDX(x, y, z)] = OBSID;
                } else if (rnd() % 150 == 0) { /* parlaktas kumeleri */
                    world[IDX(x, h + 1, z)] = GLOW;
                    if (rnd() & 1) world[IDX(x, h + 2, z)] = GLOW;
                }
            }
        }
    /* lav gollerinin kiyisinda obsidyen kabuk */
    for (int z = 1; z < WZ - 1; z++)
        for (int x = 1; x < WX - 1; x++)
            for (int y = ZIG_LAVA - 4; y <= ZIG_LAVA + 2; y++) {
                if (world[IDX(x, y, z)] != NETHER) continue;
                int near = 0;
                for (int d = 0; d < 6; d++) if (world[IDX(x + FN[d][0], y + FN[d][1], z + FN[d][2])] == LAVA) near = 1;
                if (near && hsh(x, y, z) % 100 < 40) world[IDX(x, y, z)] = OBSID;
            }
    /* kayalarin icinde lav cepleri */
    for (int p = 0; p < 46; p++) {
        int cx = 10 + (int)(rnd() % (WX - 20)), cz = 10 + (int)(rnd() % (WZ - 20));
        float pdx = (float)(cx - ZIG_X), pdz = (float)(cz - ZIG_Z);
        if (pdx * pdx + pdz * pdz < 18.0f * 18.0f) continue;
        int top = WY - 3;
        while (top > 2 && world[IDX(cx, top, cz)] == AIR) top--;
        int cy = top - 3 - (int)(rnd() % 5), r = 2 + (int)(rnd() % 2);
        if (cy < 4) continue;
        for (int dz = -r; dz <= r; dz++)
            for (int dy = -r; dy <= r; dy++)
                for (int dx = -r; dx <= r; dx++) {
                    if (dx * dx + dy * dy + dz * dz > r * r + 1 || !inb(cx + dx, cy + dy, cz + dz)) continue;
                    if (world[IDX(cx + dx, cy + dy, cz + dz)] == NETHER) world[IDX(cx + dx, cy + dy, cz + dz)] = LAVA;
                }
    }
    /* donus portali: 4x5 obsidyen cerceve, alt sirasi zemine gomulu (icerisi yuruyerek girilir) */
    for (int h = -1; h <= 3; h++)
        for (int dx = -1; dx <= 2; dx++) {
            int edge = (dx == -1 || dx == 2 || h == -1 || h == 3);
            wset(ZIG_X + dx, ZIG_Y + h, ZIG_Z, edge ? ((hsh(ZIG_X + dx, h, ZIG_Z) % 5 == 0) ? CRYOBS : OBSID) : ZPORTAL);
        }
    wset(ZIG_X - 2, ZIG_Y, ZIG_Z + 1, GLOW); wset(ZIG_X + 3, ZIG_Y, ZIG_Z + 1, GLOW);
    wset(ZIG_X - 2, ZIG_Y - 1, ZIG_Z + 1, MAGMA); wset(ZIG_X + 3, ZIG_Y - 1, ZIG_Z + 1, MAGMA);
    world = worlds[0];
}

/* ---- VOID boyutu: bos uzayda yuzen, parca parca adalar (karanlik dunyanin bellegini kullanir) ---- */
static void void_island(int cx, int cy, int cz, int rad, int depth, int big) {
    u32 sd = hsh(cx, cy, cz);
    float ox = (float)(sd & 255), oz = (float)((sd >> 8) & 255);
    int ext = rad + 5;
    for (int dz = -ext; dz <= ext; dz++)
        for (int dx = -ext; dx <= ext; dx++) {
            int x = cx + dx, z = cz + dz;
            if (x < 1 || z < 1 || x >= WX - 1 || z >= WZ - 1) continue;
            float d = sqrtf((float)(dx * dx + dz * dz));
            float r = rad * (0.72f + 0.55f * fbm2(x * 0.17f + ox, z * 0.17f + oz)); /* duzensiz kenar */
            if (d > r) continue;
            float t = d / r;
            int th = (int)(depth * (1.0f - t * t) * (0.65f + 0.7f * fbm2(x * 0.23f + oz, z * 0.23f + ox)) + 0.5f); /* alta dogru sivrilir */
            if (th < 1) th = 1;
            for (int y = cy - th; y <= cy; y++) {
                if (y < 1 || y >= WY - 2) continue;
                u8 b = STONE;
                if (y == cy) b = DARKROCK;
                else if (y < cy - th / 2 && hsh(x, y, z) % 7 == 0) b = OBSID;
                else if (y < cy - 1 && hsh(x, y, z) % 53 == 0) b = CRYOBS;
                world[IDX(x, y, z)] = b;
            }
            if (big && d > 4.0f && cy + 3 < WY - 2 && rnd() % 46 == 0) { /* yol gosteren parlak kristaller */
                world[IDX(x, cy + 1, z)] = GLOW;
                if (rnd() & 1) world[IDX(x, cy + 2, z)] = GLOW;
            }
        }
}
static void gen_void(void) {
    u8 *keep = world;
    world = worlds[1];
    memset(world, 0, NW);
    int ix[48], iy[48], iz[48], ir[48], n = 0;
    void_island(VOID_X, VOID_Y, VOID_Z, 15, 15, 1); /* ortada buyuk ada: dusunce buraya ineriz */
    ix[0] = VOID_X; iy[0] = VOID_Y; iz[0] = VOID_Z; ir[0] = 15; n = 1;
    for (int tries = 0; tries < 900 && n < 34; tries++) {
        int r = 3 + (int)(rnd() % 8);
        int x = 14 + r + (int)(rnd() % (WX - 28 - 2 * r)), z = 14 + r + (int)(rnd() % (WZ - 28 - 2 * r)), y = 16 + (int)(rnd() % 34);
        int ok = 1;
        for (int i = 0; i < n && ok; i++) {
            float dx = (float)(x - ix[i]), dy = (float)(y - iy[i]), dz = (float)(z - iz[i]), m = (float)(ir[i] + r + 8);
            if (dx * dx + dy * dy + dz * dz < m * m) ok = 0;
        }
        if (!ok) continue;
        ix[n] = x; iy[n] = y; iz[n] = z; ir[n] = r; n++;
        void_island(x, y, z, r, 4 + r, 1);
    }
    for (int i = 0; i < 110; i++) { /* parca parca kucuk kayalar */
        int x = 8 + (int)(rnd() % (WX - 16)), z = 8 + (int)(rnd() % (WZ - 16)), y = 8 + (int)(rnd() % 46);
        float dx = (float)(x - VOID_X), dz = (float)(z - VOID_Z);
        if (dx * dx + dz * dz < 24 * 24 && y > VOID_Y - 18) continue; /* orta adanin ustunu ve yanini acik birak */
        void_island(x, y, z, 1 + (int)(rnd() % 2), 2 + (int)(rnd() % 3), 0);
    }
    world = keep;
}

/* ---- yeralti canavar odalari: kucuk tas oda, ortada canavar kafesi, sandiklar ve esyalar ---- */
#define MAXDUNG 14
static int dg_x[MAXDUNG], dg_z[MAXDUNG], dg_n;
static void build_dungeon(int cx, int fy, int cz, int rx, int rz, int dir) {
    for (int y = fy; y <= fy + 4; y++)
        for (int z = cz - rz - 1; z <= cz + rz + 1; z++)
            for (int x = cx - rx - 1; x <= cx + rx + 1; x++) {
                int shell = (x < cx - rx || x > cx + rx || z < cz - rz || z > cz + rz || y == fy || y == fy + 4);
                u8 b = AIR;
                if (shell) {
                    u32 q = hsh(x, y, z) % 100;
                    if (y == fy) b = q < 50 ? COBBLE : (q < 75 ? MOSS : GRAVEL);
                    else b = q < 72 ? COBBLE : (q < 92 ? STONE : MOSS);
                }
                wset(x, y, z, b);
            }
    wset(cx, fy + 1, cz, SPAWNER);
    /* kose isiklari ve kitaplik */
    wset(cx - rx, fy + 3, cz - rz, GLOW); wset(cx + rx, fy + 3, cz + rz, GLOW);
    wset(cx + rx, fy + 1, cz - rz, BOOKS); wset(cx + rx, fy + 2, cz - rz, BOOKS);
    /* iki sandik: duvar diplerinde */
    gen_chest(cx - rx, fy + 1, cz + rz, 3);
    gen_chest(cx - rx + 1 + (int)(rnd() % (2 * rx - 1)), fy + 1, cz - rz, 3);
    /* kapi: magaraya acilan 2 yuksekliginde acik */
    if (dir >= 0) {
        int ddx = dir == 0 ? 1 : (dir == 1 ? -1 : 0), ddz = dir == 2 ? 1 : (dir == 3 ? -1 : 0);
        int wx0 = cx + ddx * (rx + 1), wz0 = cz + ddz * (rz + 1);
        for (int k = 0; k <= 24; k++) {
            int x = wx0 + ddx * k, z = wz0 + ddz * k;
            if (!inb(x, fy + 1, z)) break;
            if (k > 0 && world[IDX(x, fy + 1, z)] == AIR && world[IDX(x, fy + 2, z)] == AIR) break; /* magaraya ulasti */
            wset(x, fy + 1, z, AIR); wset(x, fy + 2, z, AIR);
        }
    }
}
/* odanin dort yonunden magaraya (acik hava) uzaklik; bulunamazsa -1 */
static int dungeon_exit(int cx, int fy, int cz, int rx, int rz) {
    static const int DX[4] = {1, -1, 0, 0}, DZ[4] = {0, 0, 1, -1};
    int best = -1, bd = 99;
    for (int d = 0; d < 4; d++) {
        int x0 = cx + DX[d] * (rx + 2), z0 = cz + DZ[d] * (rz + 2);
        for (int k = 0; k <= 22; k++) {
            int x = x0 + DX[d] * k, z = z0 + DZ[d] * k;
            if (!inb(x, fy + 1, z)) break;
            u8 b = world[IDX(x, fy + 1, z)];
            if (b == AIR && world[IDX(x, fy + 2, z)] == AIR) { if (k < bd) { bd = k; best = d; } break; }
            if (is_water(b) || b == LAVA) break;
        }
    }
    return best;
}
static void gen_dungeons(void) {
    dg_n = 0;
    for (int pass = 0; pass < 2; pass++) /* 0: magaraya baglananlar, 1: kapali (kazarak ulasilir) odalar */
        for (int t = 0; t < 9000 && dg_n < (pass ? 9 : 11); t++) {
            int rx = 2 + (int)(rnd() % 2), rz = 2 + (int)(rnd() % 2);
            int x = 10 + (int)(rnd() % (WX - 20)), z = 10 + (int)(rnd() % (WZ - 20));
            int h = hmap[x + WX * z];
            if (h < 22) continue;
            int hi = h - 12 < 26 ? h - 12 : 26;
            if (hi <= 7) continue;
            int fy = 6 + (int)(rnd() % (hi - 6));
            if (abs(x - cave.x) < 24 && abs(z - cave.z) < 24) continue;
            int ok = 1;
            for (int i = 0; i < dg_n; i++) if (abs(x - dg_x[i]) < 30 && abs(z - dg_z[i]) < 30) ok = 0;
            if (!ok) continue;
            int open = 0, tot = 0;
            for (int y = fy; y <= fy + 4; y++)
                for (int zz = z - rz - 1; zz <= z + rz + 1; zz++)
                    for (int xx = x - rx - 1; xx <= x + rx + 1; xx++) { tot++; u8 b = world[IDX(xx, y, zz)]; if (!solid_b(b) || b == GRAVEL) open++; }
            if (open * 100 > tot * 14) continue;
            int dir = dungeon_exit(x, fy, z, rx, rz);
            if (pass == 0 && dir < 0) continue;
            if (pass == 1 && dir >= 0) dir = -1; /* kapali oda */
            build_dungeon(x, fy, z, rx, rz, dir);
            dg_x[dg_n] = x; dg_z[dg_n] = z; dg_n++;
        }
}
static void gen_structures(void) {
    memset(chests, 0, sizeof(chests));
    memset(&cave, 0, sizeof(cave)); memset(&ruin, 0, sizeof(ruin));
    pick_cave_site();   /* kuzey kenar: tam orta ya da kose */
    grade_plaza();      /* kapinin onu duz */
    raise_rim();        /* yalnizca kuzey (kapi) kenarinda dag */
    pick_peaks(); raise_peaks(); /* birkac bagimsiz tepe, adalarda da */
    build_cave(cave.x, cave.y, cave.z, 0);
    find_site(16, 34, 6, 10, WX - 11, 10, WZ - 11, cave.x, cave.z, 22, &ruin.x, &ruin.y, &ruin.z);
    if (ruin.y < SEA + 2) ruin.y = SEA + 2;
    if (ruin.y > WY - 14) ruin.y = WY - 14;
    ruin.on = 1;
    build_ruin(ruin.x, ruin.y, ruin.z);
    /* magara sandiklari */
    for (int t = 0, n = 0; t < 40000 && n < 14; t++) {
        int x = 3 + rnd() % (WX - 6), z = 3 + rnd() % (WZ - 6), h = hmap[x + WX * z];
        if (h < 12) continue;
        int y = 4 + rnd() % (h - 10);
        while (y > 3 && world[IDX(x, y - 1, z)] == AIR) y--;
        u8 under = world[IDX(x, y - 1, z)];
        if (world[IDX(x, y, z)] != AIR || world[IDX(x, y + 1, z)] != AIR || !(under == STONE || under == GRAVEL || under == COAL)) continue;
        if (abs(x - cave.x) < 12 && abs(z - cave.z) < 13) continue;
        gen_chest(x, y, z, 0);
        n++;
    }
    gen_dungeons();
    gen_dark();
    gen_zigher();
}

/* ---- boyut gecisi ve magara kapisi ---- */
static void set_dim(int d) {
    cur_dim = d; world = (d == 0 && mtn) ? worlds[4] : worlds[d == 3 ? 1 : (d == 4 ? 3 : d)];
    for (int z = 0; z < WZ; z++) for (int x = 0; x < WX; x++) update_top(x, z);
}
static void spawn_mob(int type, float x, float y, float z);
static void light_animals(void) { /* aydinlik dunyaya her girista kapinin cevresine koyun / domuz */
    int placed = 0;
    for (int tries = 0; tries < 2000 && placed < 14; tries++) {
        int range = tries < 400 ? 24 : (tries < 1000 ? 50 : 85);
        int px = cave.x + (int)(rndf() * range * 2 - range), pz = cave.z + 8 + (int)(rndf() * range * 2 - range);
        if (px < 2 || pz < 2 || px >= WX - 2 || pz >= WZ - 2) continue;
        int y = topy[px + WX * pz];
        if (y < SEA || gb(px, y, pz) != GRASS || solid_b(gb(px, y + 1, pz)) || solid_b(gb(px, y + 2, pz))) continue;
        spawn_mob(placed < 7 ? MOB_SHEEP : MOB_PIG, px + .5f, y + 1, pz + .5f);
        placed++;
    }
}
static void change_dim(int d) {
    if (d != 3) { memset(&dev, 0, sizeof(dev)); fin.softland = 0; }
    fall_land_all();
    boss_dim_change();
    set_dim(d);
    reset_entities();
    if (LIGHTW) light_animals();
    rebuild_all();
    sim_rescan();
}
static int zov_on, zov_x, zov_y, zov_z; /* Zigher'e girilen yeryuzu portal hucresi */
static float zp_t;
static int zp_latch;
static void travel_zigher(void) {
    if (cur_dim == 0) {
        zov_x = (int)floorf(pl.x); zov_y = (int)floorf(pl.y); zov_z = (int)floorf(pl.z); zov_on = 1;
        change_dim(2);
        pl.x = ZIG_X + 1.0f; pl.y = (float)ZIG_Y; pl.z = ZIG_Z + 2.5f;
        yaw = PI;
        sayw("ZIGHER BOYUTU...");
    } else {
        change_dim(0);
        if (zov_on && inb(zov_x, zov_y, zov_z)) { pl.x = zov_x + .5f; pl.y = (float)zov_y; pl.z = zov_z + .5f; }
        else { pl.x = wspawnx; pl.y = wspawny; pl.z = wspawnz; }
        while (pl.y < WY && box_hit(pl.x, pl.y, pl.z, 0.3f, 1.8f)) pl.y = floorf(pl.y) + 1.0f;
        sayw("YERYUZUNE DONDUN");
    }
    pl.vx = pl.vy = pl.vz = 0; pitch = 0;
    zp_latch = 1; zp_t = 0; portal_latch = 1; fade_in = 1.0f;
}
static void update_zportal(float dt) {
    if (cur_dim == 1) return;
    int bx = (int)floorf(pl.x), bz = (int)floorf(pl.z);
    int inside = gb(bx, (int)floorf(pl.y + 0.3f), bz) == ZPORTAL || gb(bx, (int)floorf(pl.y + 1.2f), bz) == ZPORTAL;
    if (!inside) { zp_latch = 0; zp_t = fmaxf(0, zp_t - dt * 2); }
    else if (!zp_latch) {
        if (zp_t == 0) snd(SN_PORTAL, 1.0f, 0.8f);
        zp_t += dt;
        if (zp_t >= 1.6f) travel_zigher();
    }
}
static void travel(void) {
    if (gold_on) { portal_latch = 1; portal_t = 0; return; } /* portal sararirken gecilmez */
    if (!cur_dim && void_done && !reborn) { sayw(count_item(EARTHCORE) ? "CEKIRDEGI PORTALA AT!" : "KARANLIK DUNYA YOK OLDU..."); portal_latch = 1; portal_t = 0; return; }
    change_dim(!cur_dim);
    pl.x = cave.x + 0.5f; pl.y = (float)cave.y; pl.z = cave.z + 2.5f;
    pl.vx = pl.vy = pl.vz = 0; yaw = PI; pitch = 0;
    portal_latch = 1; portal_t = 0; fade_in = 1.0f;
    sayw(cur_dim ? (reborn ? "AYDINLIK DUNYA..." : "KARANLIK DUNYA...") : "YERYUZUNE DONDUN");
}
/* VOID'de asagi atladin (ada kenarindan dustun ya da dibe indin): olmezsin, dogrudan yeryuzune (normal dunyaya) donersin.
 * Magara kapisinin onunda dogarsin; DUNYA CEKIRDEGI varsa kapinin icindeki KARANLIK DUNYA PORTALINA atarak aydinlik dunya dogar. */
static void void_exit(void) {
    memset(&eon, 0, sizeof(eon));
    change_dim(0);
    if (cave.on) { pl.x = cave.x + 0.5f; pl.y = (float)cave.y; pl.z = cave.z + 2.5f; yaw = PI; }
    else { pl.x = wspawnx; pl.y = wspawny; pl.z = wspawnz; }
    while (pl.y < WY && box_hit(pl.x, pl.y, pl.z, 0.3f, 1.8f)) pl.y = floorf(pl.y) + 1.0f;
    pl.vx = pl.vy = pl.vz = 0; pl.ground = 0; pitch = 0;
    flying = 0; sprint = 0; airt = 10;
    zp_latch = 1; zp_t = 0; portal_latch = 1; portal_t = 0; fade_in = 1.0f;
    fin.flash = 0.8f; fin.shake = 0.6f;
    mus_tgt = 0; mus_it = 0;
    snd(SN_PORTAL, 1.0f, 0.7f);
    sayw(count_item(EARTHCORE) ? "YERYUZUNE DONDUN: CEKIRDEGI PORTALA AT" : "YERYUZUNE DONDUN");
}
/* Kara Seytan yenildikten sonra VOID'de asagi atladin: yaratici modda bile OLURSUN (hurt() yaratici modda hasar saymaz, o yuzden dogrudan oldurulur).
 * X ile yeniden dogunca yeryuzune donersin (respawn); envanter ve DUNYA CEKIRDEGI cebinde kalir. */
static void void_kill(void) {
    void_death = 1; hp = 0; state = ST_DEAD; flying = 0; sprint = 0; inv_t = 0;
    pl.vx = pl.vy = pl.vz = 0;
    mus_tgt = 0; mus_it = 0;
    snd(SN_HURT, 1.0f, 0.6f); snd(SN_RUMBLE, 1.0f, 0.5f);
}
#define GATE_T 4.5f
static void gate_start(void) {
    if (!cave.on || cave.state) return;
    cave.state = 1; cave.t = 0;
    snd_at(SN_CHEST, cave.x + .5f, cave.y + 1.0f, cave.z + 4.5f, 1.0f, 1.6f);
    snd(SN_RUMBLE, 1.0f, 0.72f); /* ~4 sn */
    say("MUHUR COZULUYOR...");
}
static void gate_open_blocks(void) {
    for (int y = 0; y <= 4; y++) for (int x = -1; x <= 1; x++)
        if (gb(cave.x + x, cave.y + y, cave.z) == SEAL) sb(cave.x + x, cave.y + y, cave.z, AIR);
}
static void update_cave(float dt) {
    fade_in = fmaxf(0, fade_in - dt * 1.3f);
    if (!cave.on || mtn) return; /* dag bolgesinde kapi / portal yok */
    if (cur_dim == 0) {
        float dx = pl.x - cave.x, dz = pl.z - cave.z - 3;
        if (!told_cave && dx * dx + dz * dz < 90 && fabsf(pl.y - cave.y) < 8) { told_cave = 1; say("GIZEMLI BIR MAGARA KAPISI..."); }
        dx = pl.x - ruin.x; dz = pl.z - ruin.z;
        if (ruin.on && !told_ruin && dx * dx + dz * dz < 90 && fabsf(pl.y - ruin.y) < 8) { told_ruin = 1; say("KIRIK PORTAL: OBSIDYENLE ONAR, ATESLE YAK"); }
    }
    if (cur_dim == 0 && cave.state == 1) {
        float before = cave.t;
        cave.t += dt;
        if (cave.t > 0.9f && (int)(cave.t / 0.22f) != (int)(before / 0.22f))
            spawn_particles(cave.x - 1 + rnd() % 3, cave.y + (rnd() & 1 ? 0 : 4), cave.z + 1, ROCK);
        if (cave.t >= GATE_T) {
            cave.state = 2; gate_open_blocks(); say("KAPI ACILDI!");
            snd_at(SN_DOOR, cave.x + .5f, cave.y + 1.0f, cave.z + 1.0f, 1.0f, 0.5f);
        }
    }
    int open = cur_dim == 1 || (cur_dim == 0 && cave.state == 2);
    int inside = open && pl.x > cave.x - 1 && pl.x < cave.x + 2 && pl.y > cave.y - 1 && pl.y < cave.y + 4.5f &&
                 pl.z < cave.z - 1.4f && pl.z > cave.z - 3.5f;
    if (!inside) { portal_latch = 0; portal_t = fmaxf(0, portal_t - dt * 2); }
    else if (!portal_latch) {
        if (portal_t == 0) snd(SN_PORTAL, 1.0f, 1.0f);
        portal_t += dt;
        if (portal_t >= 1.2f) travel();
    }
}

/* ---- oyuncu ---- */
static void respawn(void) {
    sneak = sneak_on = 0;
    int from_void = void_death; void_death = 0; /* VOID'de dibe dusup oldun: yeryuzunde dogarsin */
    if (cur_dim == 3 && devil_beaten && !from_void) { /* Kara Seytan yenildi: yeryuzune donus yok, VOID'in orta adasinda dogarsin */
        pl.x = VOID_X + 0.5f; pl.y = VOID_Y + 1.0f; pl.z = VOID_Z + 0.5f; pl.vx = pl.vy = pl.vz = 0;
        spawnx = pl.x; spawny = pl.y; spawnz = pl.z;
        hp = 20; airt = 10; state = ST_PLAY; flying = 0; food = 20; sat = 5; exh = 0; starveT = 0; eatT = 0;
        return;
    }
    if (cur_dim) change_dim(0);
    else if (mtn) mtn_cross(0); /* dag bolgesinde oldun: yeryuzunde dogarsin */
    if (from_void) { memset(&eon, 0, sizeof(eon)); fin.shake = 0; fin.flash = 0; mus_tgt = 0; mus_it = 0; fade_in = 1.0f; portal_latch = 1; portal_t = 0; }
    float x = wspawnx, y = wspawny, z = wspawnz;
    if (bedSet) {
        if (is_bed(gb(bedX, bedY, bedZ))) { x = bedX + .5f; y = bedY + BED_H; z = bedZ + .5f; }
        else { bedSet = 0; say("YATAGIN YOK OLMUS"); }
    }
    spawnx = x; spawny = y; spawnz = z;
    while (y < WY && box_hit(x, y, z, 0.3f, 1.8f)) y = floorf(y) + 1.0f; /* blok icinde dogma */
    pl.x = x; pl.y = y; pl.z = z; pl.vx = pl.vy = pl.vz = 0;
    hp = 20; airt = 10; state = ST_PLAY; flying = 0;
    if (dev.hs == HS_GRAB) { dev.hs = HS_IDLE; dev.hcool = 8.0f; dev.gp = 0; dev.gtm = 0; }
    food = 20; sat = 5; exh = 0; starveT = 0; eatT = 0;
}
static void set_mode(int m) { mode = m; flying = 0; if (m == 0) { hp = 20; food = 20; sat = 5; exh = 0; } }

static void spawn_mob(int type, float x, float y, float z);
static void new_game(u32 sd) {
    sneak = sneak_on = 0;
    rebuild_all();
    cur_dim = 0; mtn = 0; world = worlds[0];
    gen_world(sd);
    memset(worlds[3], 0, NW); memset(worlds[4], 0, NW);
    reset_entities();
    dayT = 0.2f; yaw = pitch = 0;
    int x = WX / 2, z = WZ / 2;
    while (topy[x + WX * z] < SEA && x < WX - 8) x++;
    wspawnx = x + .5f; wspawnz = z + .5f; wspawny = topy[x + WX * z] + 1;
    gen_structures();
    for (int zz = 0; zz < WZ; zz++) for (int xx = 0; xx < WX; xx++) update_top(xx, zz);
    wspawny = topy[x + WX * z] + 1;
    sim_rescan();
    told_cave = told_ruin = portal_latch = 0; portal_t = fade_in = 0; inv_t = 0;
    zp_t = 0; zp_latch = 0; zov_on = 0;
    memset(&fin, 0, sizeof(fin)); memset(&dev, 0, sizeof(dev)); void_done = 0; void_t = 0; can_fly = 0; devil_beaten = 0;
    memset(&eon, 0, sizeof(eon)); devil_form = 0; dmode = 0; reborn = 0; void_death = 0; gold_on = 0; gold_t = 0; gold_pop = 0;
    bedSet = 0;
    if (mode == 0) starter_kit(); else memset(inv, 0, sizeof(inv));
    respawn();
    /* baslangicin yakinina koyun ve domuz surusu */
    int placed = 0;
    for (int tries = 0; tries < 400 && placed < 8; tries++) {
        int range = tries < 200 ? 18 : 40;
        int px = (int)(wspawnx + rndf() * range * 2 - range), pz = (int)(wspawnz + rndf() * range * 2 - range);
        if (px < 2 || pz < 2 || px >= WX - 2 || pz >= WZ - 2) continue;
        int y = topy[px + WX * pz];
        if (y < SEA || gb(px, y, pz) != GRASS || solid_b(gb(px, y + 1, pz)) || solid_b(gb(px, y + 2, pz))) continue;
        spawn_mob(placed < 5 ? MOB_SHEEP : MOB_PIG, px + .5f, y + 1, pz + .5f);
        placed++;
    }
}

/* ---- kaydet / yukle ---- */
typedef struct { char magic[8]; u32 seed; float t, px, py, pz, yaw, pitch, hp; int mode, hot; Slot inv[36]; } SaveHdr;
typedef struct { u8 id, n; } Slot1;
typedef struct { char magic[8]; u32 seed; float t, px, py, pz, yaw, pitch, hp; int mode, hot; Slot1 inv[36]; } SaveHdr1;
typedef struct { int bedSet, bx, by, bz; float wx, wy, wz; } SaveBed; /* MCPSP03 eki */
typedef struct { int zov_on, zov_x, zov_y, zov_z; } SaveZ; /* MCPSP05 eki: Zigher donus noktasi + 3 dunya */
typedef struct { int dim; Gate cave; Ruin ruin; int told_cave, told_ruin, nchest; } SaveExt; /* MCPSP04 eki + sandiklar + 2 dunya */
static u8 remap_v1(u8 id) { return id < 22 ? id : (id == 22 ? PORK : (id == 23 ? COOKED : (id == 24 ? STICK : TOOL0 + (id - 25)))); }
/* Kayit oyunun kendi klasorune yazilir (PSP Go dahili bellekte de calisir).
 * Eski MiniCraft kayitlari da okunur. */
static const char *SAVE_PATHS[] = {
    "world.sav",
    "ms0:/PSP/GAME/MinerCraft/world.sav", "ef0:/PSP/GAME/MinerCraft/world.sav",
    "ms0:/PSP/GAME/MiniCraft/world.sav",  "ef0:/PSP/GAME/MiniCraft/world.sav"
};
#define NSAVE ((int)(sizeof(SAVE_PATHS) / sizeof(SAVE_PATHS[0])))

static int rle_write(FILE *f, const u8 *w) {
    static u8 buf[4096];
    int bn = 0, i = 0, ok = 1;
    while (i < NW && ok) {
        u8 v = w[i]; int run = 1;
        while (i + run < NW && run < 255 && w[i + run] == v) run++;
        buf[bn++] = run; buf[bn++] = v; i += run;
        if (bn >= 4094) { ok = fwrite(buf, 1, bn, f) == (size_t)bn; bn = 0; }
    }
    if (bn && ok) ok = fwrite(buf, 1, bn, f) == (size_t)bn;
    return ok;
}
static int save_world(void) {
    FILE *f = NULL;
    sd_abort(); /* Kum Dinozoru savasi: kemikler ve sandik geri konur */
    yt_abort(); /* Yeti savasi: duvar geri konur */
    fall_land_all();
    for (int i = 0; i < 3 && !f; i++) {
        if (i == 1) { sceIoMkdir("ms0:/PSP/GAME", 0777); sceIoMkdir("ms0:/PSP/GAME/MinerCraft", 0777); }
        if (i == 2) sceIoMkdir("ef0:/PSP/GAME/MinerCraft", 0777);
        f = fopen(SAVE_PATHS[i], "wb");
    }
    if (!f) return 0;
    SaveHdr h; memset(&h, 0, sizeof(h));
    memcpy(h.magic, "MCPSP05", 8);
    h.seed = seed; h.t = dayT; h.px = pl.x; h.py = pl.y; h.pz = pl.z; h.yaw = yaw; h.pitch = pitch;
    h.hp = hp; h.mode = mode; h.hot = hot; memcpy(h.inv, inv, sizeof(inv));
    SaveBed sv = { bedSet, bedX, bedY, bedZ, wspawnx, wspawny, wspawnz };
    SaveExt ex = { cur_dim | (void_done ? 8 : 0) | (can_fly ? 16 : 0) | (devil_beaten ? 32 : 0) | (devil_form ? 64 : 0) | (reborn ? 128 : 0) | (mtn ? 256 : 0), cave, ruin, told_cave, told_ruin, 0 }; /* bit 3: dunya yikildi (VOID var) */
    for (int i = 0; i < MAXCHEST; i++) ex.nchest += chests[i].used != 0;
    int ok = fwrite(&h, sizeof(h), 1, f) == 1 && fwrite(&sv, sizeof(sv), 1, f) == 1 && fwrite(&ex, sizeof(ex), 1, f) == 1;
    for (int i = 0; i < MAXCHEST && ok; i++)
        if (chests[i].used) ok = fwrite(&chests[i], sizeof(Chest), 1, f) == 1;
    if (ok) { SaveZ zs = { zov_on, zov_x, zov_y, zov_z }; ok = fwrite(&zs, sizeof(zs), 1, f) == 1; }
    if (ok) ok = rle_write(f, worlds[0]) && rle_write(f, worlds[1]) && rle_write(f, worlds[2]) && rle_write(f, worlds[3]) && rle_write(f, worlds[4]);
    if (fclose(f) != 0) ok = 0;
    return ok;
}
static int load_world(void) {
    FILE *f = NULL;
    for (int i = 0; i < NSAVE && !f; i++) f = fopen(SAVE_PATHS[i], "rb");
    if (!f) return 0;
    SaveHdr h; memset(&h, 0, sizeof(h));
    char mg[8];
    if (fread(mg, 1, 8, f) != 8) { fclose(f); return 0; }
    fseek(f, 0, SEEK_SET);
    SaveBed sv; memset(&sv, 0, sizeof(sv));
    SaveExt ex; memset(&ex, 0, sizeof(ex));
    static Chest tc[MAXCHEST];
    memset(tc, 0, sizeof(tc));
    SaveZ zs; memset(&zs, 0, sizeof(zs));
    int v5 = !memcmp(mg, "MCPSP05", 8), v4 = v5 || !memcmp(mg, "MCPSP04", 8), v3 = !memcmp(mg, "MCPSP03", 8);
    if (v4 || v3 || !memcmp(mg, "MCPSP02", 8)) {
        if (fread(&h, sizeof(h), 1, f) != 1 || ((v3 || v4) && fread(&sv, sizeof(sv), 1, f) != 1)) { fclose(f); return 0; }
        if (v4) {
            if (fread(&ex, sizeof(ex), 1, f) != 1 || ex.nchest < 0 || ex.nchest > MAXCHEST) { fclose(f); return 0; }
            if (ex.nchest && fread(tc, sizeof(Chest), ex.nchest, f) != (size_t)ex.nchest) { fclose(f); return 0; }
            if (v5 && fread(&zs, sizeof(zs), 1, f) != 1) { fclose(f); return 0; }
        }
    } else if (!memcmp(mg, "MCPSP01", 8)) {
        SaveHdr1 o;
        if (fread(&o, sizeof(o), 1, f) != 1) { fclose(f); return 0; }
        h.seed = o.seed; h.t = o.t; h.px = o.px; h.py = o.py; h.pz = o.pz; h.yaw = o.yaw; h.pitch = o.pitch;
        h.hp = o.hp; h.mode = o.mode; h.hot = o.hot;
        for (int q = 0; q < 36; q++) { h.inv[q].id = remap_v1(o.inv[q].id); h.inv[q].n = o.inv[q].n; }
    } else { fclose(f); return 0; }
    /* bozuk dosya mevcut dunyayi bozmasin diye once gecici bellege acilir */
    rebuild_all();
    int total = v5 ? 3 * NW : (v4 ? 2 * NW : NW);
    u8 *tmp = (u8 *)malloc(total);
    if (!tmp) { fclose(f); return 0; }
    static u8 buf[4096];
    int i = 0, run = -1; size_t r;
    int all = v5 ? total + 2 * NW : total; /* col ve dag bolgesi gecici bellege degil dogrudan yerine okunur */
    memset(worlds[3], 0, NW); memset(worlds[4], 0, NW);
    while (i < all && (r = fread(buf, 1, sizeof(buf), f)) > 0)
        for (size_t k = 0; k < r && i < all; k++) {
            if (run < 0) run = buf[k];
            else {
                int n = run < all - i ? run : all - i, end = i + n;
                u8 val = buf[k], bv = is_block(val) ? val : AIR;
                for (int seg = 0; seg < 3; seg++) { /* 0: yeryuzu / karanlik / zigher (gecici), 1: col, 2: dag bolgesi */
                    int s0 = seg == 0 ? 0 : (seg == 1 ? total : total + NW), s1 = seg == 0 ? total : (seg == 1 ? total + NW : total + 2 * NW);
                    int lo = i > s0 ? i : s0, hi = end < s1 ? end : s1;
                    if (hi <= lo) continue;
                    if (seg == 0) memset(tmp + lo, val, hi - lo); else memset(worlds[seg == 1 ? 3 : 4] + (lo - s0), bv, hi - lo);
                }
                i += n; run = -1;
            }
        }
    fclose(f);
    if (i < total) { free(tmp); return 0; }
    if (i < total + NW) memset(worlds[3], 0, NW); /* eski kayit: col ilk giriste uretilir */
    if (i < total + 2 * NW) memset(worlds[4], 0, NW); /* eski kayit: dag bolgesi ilk giriste uretilir */
    memset(worlds[1], 0, NW); memset(worlds[2], 0, NW);
    u8 *dst = &worlds[0][0];
    for (int k = 0; k < total; k++) {
        u8 b = (is_block(tmp[k]) && tmp[k] != FIRE) ? tmp[k] : AIR;
        if (k < NW) dst[k] = b; else if (k < 2 * NW) worlds[1][k - NW] = b; else worlds[2][k - 2 * NW] = b;
    }
    free(tmp);
    if (!v5) gen_zigher(); /* eski kayitlarda Zigher yoktur: yeniden uretilir */
    /* eski kayitlarda magara, portal ve sandik yoktur */
    cave = ex.cave; ruin = ex.ruin; told_cave = ex.told_cave; told_ruin = ex.told_ruin;
    if (cave.x < 10 || cave.x >= WX - 10 || cave.z < 8 || cave.z >= WZ - 8 || cave.y < 2 || cave.y >= WY - 8) cave.on = 0;
    int edim = ex.dim & 7;
    void_done = v5 && (ex.dim & 8) != 0;
    can_fly = v5 && (ex.dim & 16) != 0; devil_beaten = v5 && (ex.dim & 32) != 0;
    devil_form = v5 && (ex.dim & 64) != 0; dmode = 0; reborn = v5 && (ex.dim & 128) != 0; memset(&eon, 0, sizeof(eon)); void_death = 0; gold_on = 0; gold_t = 0; gold_pop = 0;
    memset(&fin, 0, sizeof(fin)); memset(&dev, 0, sizeof(dev)); void_t = 0;
    cur_dim = (v4 && cave.on && edim == 1 && (!void_done || reborn)) ? 1 : ((v5 && edim == 2) ? 2 : ((v5 && void_done && edim == 3) ? 3 : ((v5 && edim == 4 && worlds[3][0] == BEDROCK) ? 4 : 0)));
    zov_on = v5 && zs.zov_on && inb(zs.zov_x, zs.zov_y, zs.zov_z); zov_x = zs.zov_x; zov_y = zs.zov_y; zov_z = zs.zov_z;
    { int ext_ok = worlds[4][0] == BEDROCK && worlds[4][IDX(1, 0, 0)] == GLOW; /* arenali surum */
      if (!ext_ok) memset(worlds[4], 0, NW);
      ext_bad = v5 && (ex.dim & 256) != 0 && !ext_ok;
      mtn = v5 && (ex.dim & 256) != 0 && ext_ok; } /* dag bolgesinde kaydedildiyse orada baslar */
    world = (cur_dim == 0 && mtn) ? worlds[4] : worlds[cur_dim == 3 ? 1 : (cur_dim == 4 ? 3 : cur_dim)];
    boss_load_check();
    memset(chests, 0, sizeof(chests));
    for (int c = 0; c < ex.nchest; c++) {
        Chest *s = &tc[c];
        if (!s->used || s->dim == 3 || s->dim > 5 || !inb(s->x, s->y, s->z)) continue;
        for (int q = 0; q < 27; q++) if (s->s[q].id >= NB || !s->s[q].n) memset(&s->s[q], 0, sizeof(Slot));
        chests[c] = *s;
    }
    seed = h.seed; dayT = h.t; pl.x = h.px; pl.y = h.py; pl.z = h.pz; yaw = h.yaw; pitch = h.pitch;
    hp = h.hp; mode = h.mode ? 1 : 0; hot = (h.hot >= 0 && h.hot < 9) ? h.hot : 0;
    memcpy(inv, h.inv, sizeof(inv));
    for (int q = 0; q < 36; q++) if (inv[q].id >= NB || !inv[q].n) memset(&inv[q], 0, sizeof(Slot));
    pl.vx = pl.vy = pl.vz = 0; flying = 0; sneak = sneak_on = 0; food = 20; sat = 5; exh = 0; airt = 10;
    spawnx = pl.x; spawny = pl.y; spawnz = pl.z;
    if (v3 || v4) { bedSet = sv.bedSet && inb(sv.bx, sv.by, sv.bz); bedX = sv.bx; bedY = sv.by; bedZ = sv.bz; wspawnx = sv.wx; wspawny = sv.wy; wspawnz = sv.wz; }
    else { bedSet = 0; wspawnx = pl.x; wspawny = pl.y; wspawnz = pl.z; }
    if (ext_bad) { pl.x = wspawnx; pl.y = wspawny; pl.z = wspawnz; spawnx = pl.x; spawny = pl.y; spawnz = pl.z; } /* eski dag bolgesi gecersiz: yeryuzunde baslar */
    reset_entities();
    for (int z = 0; z < WZ; z++) for (int x = 0; x < WX; x++) update_top(x, z);
    sim_rescan();
    if (cur_dim == 3 && pl.y < 0.5f) { pl.x = VOID_X + 0.5f; pl.y = VOID_Y + 1.0f; pl.z = VOID_Z + 0.5f; pl.vx = pl.vy = pl.vz = 0; } /* eski kayit: dipte kaydedilmis */
    if (cur_dim == 3) { void_t = 30.0f; if (!devil_beaten) devil_start(1); } /* VOID'de kaydedildiyse Kara Seytan zaten gelmistir */
    if (cave.on && cave.state == 1) { /* acilirken kaydedildiyse acik say */
        u8 *keep = world;
        world = worlds[0];
        for (int y = 0; y <= 4; y++) for (int x = -1; x <= 1; x++)
            if (world[IDX(cave.x + x, cave.y + y, cave.z)] == SEAL) world[IDX(cave.x + x, cave.y + y, cave.z)] = AIR;
        world = keep;
        cave.state = 2;
    }
    portal_latch = 1; portal_t = fade_in = 0; zp_latch = 1; zp_t = 0;
    return 1;
}

/* ---- ray ---- */
typedef struct { int hit, x, y, z, px, py, pz; float dist; } Ray;
static void look_dir(float *dx, float *dy, float *dz) {
    *dx = -sinf(yaw) * cosf(pitch); *dy = sinf(pitch); *dz = -cosf(yaw) * cosf(pitch);
}
/* isin - kutu kesisimi; girdigi ekseni de verir */
static int ray_box1(const float *e, const float *d, const int *c, const float *q, float *dist, int *axis) {
    float t0 = -1e9f, t1 = 1e9f;
    *axis = -1;
    for (int i = 0; i < 3; i++) {
        float o = e[i] - c[i];
        if (fabsf(d[i]) < 1e-6f) { if (o < q[i] || o > q[i + 3]) return 0; continue; }
        float a = (q[i] - o) / d[i], z = (q[i + 3] - o) / d[i];
        if (a > z) { float s = a; a = z; z = s; }
        if (a > t0) { t0 = a; *axis = i; }
        if (z < t1) t1 = z;
    }
    if (t0 > t1 || t1 < 0) return 0;
    if (t0 < 0) { t0 = 0; *axis = -1; }
    *dist = t0;
    return 1;
}
static int ray_box(const float *e, const float *d, const int *c, u8 b, float *dist, int *axis) {
    float q[6], q2[6];
    block_box(b, q);
    int hit = ray_box1(e, d, c, q, dist, axis);
    if (block_box2(b, q2)) { /* merdiven: iki kutudan yakin olani */
        float d2; int a2;
        if (ray_box1(e, d, c, q2, &d2, &a2) && (!hit || d2 < *dist)) { *dist = d2; *axis = a2; hit = 1; }
    }
    return hit;
}
static Ray cast_ex(float reach, int hit_water) { /* voksel DDA: kesin ve hizli */
    Ray r; memset(&r, 0, sizeof(r));
    float d[3]; look_dir(&d[0], &d[1], &d[2]);
    float e[3] = {pl.x, pl.y + eyeH, pl.z};
    int c[3], st[3], last[3];
    float tmax[3], td[3];
    for (int i = 0; i < 3; i++) {
        c[i] = (int)floorf(e[i]); last[i] = c[i];
        st[i] = d[i] >= 0 ? 1 : -1;
        td[i] = fabsf(d[i]) > 1e-6f ? 1.0f / fabsf(d[i]) : 1e9f;
        tmax[i] = (d[i] >= 0 ? (c[i] + 1 - e[i]) : (e[i] - c[i])) * td[i];
    }
    float t = 0;
    while (t < reach) {
        u8 b = gb(c[0], c[1], c[2]);
        if (b != AIR && b != PORTAL && b != ZPORTAL && (!is_water(b) || (hit_water && b == WATER))) {
            float dist = t;
            int axis = -1, ok = 1;
            if (partial_b(b)) ok = ray_box(e, d, c, b, &dist, &axis) && dist < reach; /* bos kismindan gecilir */
            if (ok) {
                r.hit = 1; r.x = c[0]; r.y = c[1]; r.z = c[2];
                if (axis >= 0) { last[0] = c[0]; last[1] = c[1]; last[2] = c[2]; last[axis] -= st[axis]; }
                r.px = last[0]; r.py = last[1]; r.pz = last[2]; r.dist = dist;
                return r;
            }
        }
        int a = tmax[0] < tmax[1] ? (tmax[0] < tmax[2] ? 0 : 2) : (tmax[1] < tmax[2] ? 1 : 2);
        last[0] = c[0]; last[1] = c[1]; last[2] = c[2];
        c[a] += st[a]; t = tmax[a]; tmax[a] += td[a];
    }
    return r;
}
static Ray cast(float reach) { return cast_ex(reach, 0); }
static int mob_hostile(int t) { return t == MOB_ZOMBIE || t == MOB_SHEERHA; }
static float mob_hw(int t) { return (t == MOB_ZOMBIE || t == MOB_VILLAGER) ? 0.3f : 0.4f; }
static float mob_h(int t) { return (t == MOB_ZOMBIE || t == MOB_VILLAGER) ? 1.8f : (t == MOB_SHEEP ? 1.15f : (t == MOB_GOAT ? 1.05f : 0.9f)); }
static int mob_ray(float reach, float *dist) {
    float dx, dy, dz; look_dir(&dx, &dy, &dz);
    float ex = pl.x, ey = pl.y + eyeH, ez = pl.z;
    for (float t = 0.3f; t < reach; t += 0.1f) {
        float x = ex + dx * t, y = ey + dy * t, z = ez + dz * t;
        for (int i = 0; i < MAXMOB; i++) if (mobs[i].alive) {
            float h = mob_h(mobs[i].type), w = mob_hw(mobs[i].type) + 0.06f;
            if (fabsf(x - mobs[i].e.x) < w && fabsf(z - mobs[i].e.z) < w && y > mobs[i].e.y && y < mobs[i].e.y + h) { *dist = t; return i; }
        }
    }
    return -1;
}

static int tool_kind(u8 id) { return (id >= TOOL0 && id <= TOOL_LAST) ? (id - TOOL0) / 4 : (id == BONESWORD ? 3 : -1); } /* KEMIK KILICI de kilictir */
static int tool_tier(u8 id) { return id == BONESWORD ? 2 : (id - TOOL0) % 4; } /* demir kilici gucunde */
static int best_kind(u8 b) {
    switch (b) {
    case STONE: case COBBLE: case COAL: case IRON: case GOLD: case DIAMOND: case BRICK: case GLOW: case FURNACE: case SANDSTONE: case SBRICK: case ICE: case STAIRC: case STAIRV + 3 ... STAIRV + 5: case SPAWNER: case REQORE: return 0;
    case LOG: case PLANKS: case BOOKS: case WORKBENCH: case CHEST ... CHEST_LAST: case DOOR ... DOOR_LAST: case STAIRW: return 1;
    case STAIRV ... STAIRV + 2: return 1;
    case GRASS: case DIRT: case SAND: case GRAVEL: case SNOW: case FARM: case FARM_WET: case MOSS: return 2;
    case OBSID: case CRYOBS: case NETHER: case MAGMA: case GOLDB: case ROCK: case DARKROCK: return 0;
    }
    return -1;
}
static int req_tier(u8 b) {
    switch (b) {
    case STONE: case COBBLE: case BRICK: case COAL: case FURNACE: case SANDSTONE: case SBRICK:
    case NETHER: case MAGMA: case ROCK: case DARKROCK: case STAIRC: case STAIRV + 3 ... STAIRV + 5: return 0;
    case IRON: case SPAWNER: return 1;
    case GOLD: case DIAMOND: case GOLDB: case OBSID: case REQORE: return 2; /* obsidyen artik demir kazmayla kirilir */
    case CRYOBS: return 3;
    }
    return -1;
}
static int can_harvest(u8 b) {
    int rq = req_tier(b);
    if (rq < 0 || mode == 0) return 1;
    u8 h = inv[hot].id;
    return tool_kind(h) == 0 && tool_tier(h) >= rq;
}
static float break_time(u8 b) {
    float t = BI[b].h;
    u8 h = inv[hot].id;
    if (t <= 0) return 0;
    if (h == SHEARS) { if (b == LEAVES) return 0; if (b == WOOL) return 0.2f; }
    if (best_kind(b) >= 0 && tool_kind(h) == best_kind(b)) t /= (2 + 2 * tool_tier(h));
    if (!can_harvest(b)) t *= 3.0f;
    return t;
}
static float weapon_damage(void) {
    u8 h = inv[hot].id;
    int k = tool_kind(h);
    float w = 2;
    if (k >= 0) { float t = (float)tool_tier(h); w = k == 3 ? 4 + t : (k == 1 ? 3 + t : 2 + t * 0.5f); }
    return devil_form ? w * 2.5f : w; /* Kara Seytan formu: guclu vurus */
}
static int max_dur(u8 id) {
    static const int D[4] = {60, 130, 250, 1560};
    if (id == FSTEEL) return 64;
    if (id == SHEARS) return 238;
    if (id == HOE) return 130;
    return tool_kind(id) >= 0 ? D[tool_tier(id)] : 0;
}
static void wear(int a) {
    Slot *sl = &inv[hot];
    int mx = max_dur(sl->id);
    if (!mx || mode == 0) return;
    sl->d += a;
    if (sl->d >= mx) { sl->id = 0; sl->n = 0; sl->d = 0; say("ALETIN KIRILDI"); snd(SN_BREAKTOOL, 0.8f, 1.0f); }
}
/* blok sesi: kirma, koyma ve ayak sesinde kullanilir */
static int mat_snd(u8 b) {
    switch (b) {
    case GRASS: case DIRT: case LEAVES: case TALLGRASS: case ROSE: case DANDY: case CACTUS: case MOSS: case WHEAT ... CARROT_LAST: return SN_GRASS;
    case SAND: case GRAVEL: case SNOW: case FARM: case FARM_WET: return SN_SAND;
    case LOG: case PLANKS: case BOOKS: case WORKBENCH: case CHEST ... CHEST_LAST: case DOOR ... DOOR_LAST: case STAIRW: case STAIRV ... STAIRV + 2: return SN_WOOD;
    case GLASS: case GLOW: return SN_GLASS;
    case WOOL: case TNT: case FIRE: return SN_CLOTH;
    }
    return is_bed(b) ? SN_WOOD : SN_STONE;
}
static void do_break(int x, int y, int z) {
    u8 b = gb(x, y, z);
    if (b == AIR || unbreakable(b) || is_water(b)) return;
    yt_noise(x, y, z, 1.2f);
    if (mode == 1) exh += 0.005f;
    if (b == FIRE) { sb(x, y, z, AIR); return; }
    if (is_plant(b)) {
        if (mode == 1 && inv[hot].id == SHEARS && b == TALLGRASS) { spawn_stack(b, 1, 0, x + .5f, y + .4f, z + .5f); wear(1); }
        else plant_drop(x, y, z, b);
    } else if (mode == 1) {
        u8 d = drop_of(b);
        if (b == GRAVEL && rndf() < 0.10f) d = FLINT;
        if (b == LEAVES) { float q = rndf(); d = q < 0.06f ? APPLE : (q < 0.10f ? STICK : AIR); }
        if (inv[hot].id == SHEARS && b == LEAVES) { d = b; wear(1); }
        if (d && can_harvest(b)) spawn_item(d, x + .5f, y + .5f, z + .5f, rndf() * 2 - 1, 3, rndf() * 2 - 1, 0.3f);
        if (tool_kind(inv[hot].id) >= 0) wear(tool_kind(inv[hot].id) == 3 ? 2 : 1);
    }
    boss_noise(0.55f); /* blok kirmak ses cikarir */
    spawn_particles(x, y, z, b);
    snd_at(inv[hot].id == SHEARS && (b == LEAVES || b == WOOL) ? SN_SHEAR : mat_snd(b), x + .5f, y + .5f, z + .5f, 0.9f, 0.9f + rndf() * 0.2f);
    sb(x, y, z, AIR); /* ustundeki bitki, kapi, kum vb. block_changed ile islenir */
    for (int yy = y + 1; gb(x, yy, z) == CACTUS; yy++) { /* destegi kalmayan kaktus dokulur */
        if (mode == 1) spawn_item(CACTUS, x + .5f, yy + .5f, z + .5f, rndf() * 2 - 1, 2, rndf() * 2 - 1, 0.3f);
        sb(x, yy, z, AIR);
    }
}
static int vis_to_slot(int c) { return vis_slot_order(c); } /* gorsel sira -> slot */
static void drop_slot(int si) {
    Slot *s = &inv[si];
    if (!s->id || !s->n) return;
    float dx, dy, dz; look_dir(&dx, &dy, &dz);
    spawn_d = s->d;
    spawn_item(s->id, pl.x + dx * 0.6f, pl.y + 1.4f + dy * 0.6f, pl.z + dz * 0.6f, dx * 6, dy * 6 + 2, dz * 6, 1.2f);
    if (mode == 1 && --s->n == 0) { s->id = 0; s->d = 0; }
}
static void drop_hand(void) { drop_slot(hot); }

/* ---- guncelleme ---- */
static int night(void) { return dayf < 0.35f; }

static void open_craft(int station) {
    craftSt = station; build_recipes(station); recCur = 0; state = ST_CRAFT;
    snd(station == 1 ? SN_WOOD : SN_STONE, 0.7f, 0.8f);
}
static void use_bed(int x, int y, int z) {
    if (cur_dim) { say("KARANLIKTA UYUYAMAZSIN"); return; }
    if (!mtn) { bedSet = 1; bedX = x; bedY = y; bedZ = z; } /* dag bolgesinde dogma noktasi ayarlanmaz */
    if (!(night() || timeMode == 2)) { say(mtn ? "GECE UYU" : "DOGMA NOKTASI AYARLANDI - GECE UYU"); snd(SN_CLOTH, 0.8f, 1.0f); return; }
    if (mode == 1)
        for (int i = 0; i < MAXMOB; i++) if (mobs[i].alive && mob_hostile(mobs[i].type)) {
            float dx = mobs[i].e.x - x, dy = mobs[i].e.y - y, dz = mobs[i].e.z - z;
            if (dx * dx + dy * dy + dz * dz < 64) { say("YAKINDA CANAVAR VAR!"); return; }
        }
    state = ST_SLEEP; sleepT = 0;
    snd(SN_SLEEP, 0.8f, 1.0f);
}
static void update_sleep(float dt) {
    float before = sleepT;
    sleepT += dt;
    if (before < 1.5f && sleepT >= 1.5f) { /* ekran kararinca sabah olur */
        dayT = 0.03f; timeMode = 0; dayf = clampf(sinf(dayT * 2 * PI) * 2.0f + 0.4f, 0, 1);
        for (int i = 0; i < MAXMOB; i++) if (mob_hostile(mobs[i].type)) mobs[i].alive = 0;
        if (mode == 1 && hp < 20) hp = fminf(20, hp + 6);
    }
    if (sleepT >= 2.6f) { state = ST_PLAY; say("GUNAYDIN"); }
}
static void shear_sheep(Mob *m) {
    if (m->shorn > 0) { say("YUNU HENUZ UZAMADI"); return; }
    int cnt = 1 + (int)(rndf() * 3);
    for (int q = 0; q < cnt; q++) spawn_item(WOOL, m->e.x, m->e.y + 0.9f, m->e.z, rndf() * 3 - 1.5f, 3.5f, rndf() * 3 - 1.5f, 0.4f);
    m->shorn = 60 + rndf() * 40;
    snd_at(SN_SHEAR, m->e.x, m->e.y + 0.6f, m->e.z, 1.0f, 1.0f);
    snd_at(SN_BAA, m->e.x, m->e.y + 0.6f, m->e.z, 0.7f, 1.1f);
    wear(1);
}
static int mob_voice(int t) { return t == MOB_VILLAGER ? SN_GROAN : t == MOB_PIG ? SN_OINK : ((t == MOB_SHEEP || t == MOB_GOAT) ? SN_BAA : (t == MOB_ZOMBIE ? SN_GROAN : SN_BEEP)); }
static void mob_die(Mob *m);
static void attack_mob(Mob *m, float mul, int heavy) {
    m->hp -= (mode == 0 ? 20 : weapon_damage()) * mul;
    if (inv[hot].id == BONESWORD) m->slow = 3.5f; /* kemik kilicinin normal vurusu yavaslatir */
    m->stun = heavy ? 0.55f : 0.20f; m->windup = 0; m->memory = 8.0f; m->lx = pl.x; m->lz = pl.z;
    if (heavy && m->type == MOB_SHEERHA) m->atk = fmaxf(0, m->atk - 0.6f); m->hurt = 0.35f; m->panic = 4.0f;
    float dx, dy, dz; look_dir(&dx, &dy, &dz);
    float kb = heavy ? 9.0f : 4.0f; /* ilk iki vurusta menzilde kalir */
    m->e.vx = dx * kb; m->e.vz = dz * kb; m->e.vy = heavy ? 6.0f : 3.5f;
    snd_at(SN_HIT, m->e.x, m->e.y + 0.5f, m->e.z, 0.9f, 1.0f);
    snd_at(mob_voice(m->type), m->e.x, m->e.y + 0.5f, m->e.z, 0.8f, 1.25f);
    if (mode == 1) { exh += 0.1f; if (tool_kind(inv[hot].id) >= 0) wear(tool_kind(inv[hot].id) == 3 ? 1 : 2); }
    if (m->hp <= 0) mob_die(m);
}
static void mob_die(Mob *m) {
    m->alive = 0;
    if (mode != 1) return;
    u8 dr[2] = {AIR, AIR}; int cnt[2] = {0, 0};
    if (m->type == MOB_PIG) { dr[0] = PORK; cnt[0] = 1 + (int)(rndf() * 2); }
    else if (m->type == MOB_SHEEP) { dr[0] = PORK; cnt[0] = 1; if (m->shorn <= 0) { dr[1] = WOOL; cnt[1] = 1; } }
    else if (m->type == MOB_GOAT) { dr[0] = PORK; cnt[0] = 1 + (int)(rndf() * 2); }
    else if (m->type == MOB_SHEERHA) { dr[0] = POWDER; cnt[0] = (int)(rndf() * 3); }
    else if (m->type == MOB_ZOMBIE && rndf() < 0.08f) { dr[0] = INGOT_I; cnt[0] = 1; }
    for (int k = 0; k < 2; k++)
        for (int q = 0; q < cnt[k]; q++) spawn_item(dr[k], m->e.x, m->e.y + 0.5f, m->e.z, rndf() * 2 - 1, 3, rndf() * 2 - 1, 0.3f);
}
/* oyuncunun govdesi (x,y,z)'ye konacak blogun dolu kismiyla cakisiyor mu */
static int body_in(const Ent *e, float hw, float h, int x, int y, int z, u8 b) {
    float q[6]; block_box(b, q);
    if (e->x + hw > x + q[0] && e->x - hw < x + q[3] && e->z + hw > z + q[2] && e->z - hw < z + q[5] &&
        e->y + h > y + q[1] && e->y < y + q[4]) return 1;
    if (block_box2(b, q))
        return e->x + hw > x + q[0] && e->x - hw < x + q[3] && e->z + hw > z + q[2] && e->z - hw < z + q[5] &&
               e->y + h > y + q[1] && e->y < y + q[4];
    return 0;
}
static int look_dir4(void) { /* 0:+x 1:-x 2:+z 3:-z */
    float fx = -sinf(yaw), fz = -cosf(yaw);
    return fabsf(fx) > fabsf(fz) ? (fx > 0 ? 0 : 1) : (fz > 0 ? 2 : 3);
}
static void toggle_door(int x, int y, int z) {
    u8 b = gb(x, y, z);
    if (!is_door(b)) return;
    if ((b - DOOR) & 8) y--;
    u8 lo = gb(x, y, z);
    if (!is_door(lo)) return;
    int s = (lo - DOOR) ^ 4;
    u8 nlo = DOOR + s, nhi = DOOR + (s | 8);
    int blocked = body_in(&pl, 0.3f, 1.8f, x, y, z, nlo) || body_in(&pl, 0.3f, 1.8f, x, y + 1, z, nhi);
    for (int i = 0; i < MAXMOB; i++)
        if (mobs[i].alive && body_in(&mobs[i].e, mob_hw(mobs[i].type), mob_h(mobs[i].type), x, y, z, nlo)) blocked = 1;
    if (blocked) { say("KAPININ ONUNDE BIRI VAR"); return; }
    sb(x, y, z, nlo); sb(x, y + 1, z, nhi);
    snd_at(SN_DOOR, x + .5f, y + 1.0f, z + .5f, 0.9f, (s & 4) ? 1.1f : 0.85f);
}
static void open_chest(int x, int y, int z) {
    Chest *c = chest_new(x, y, z);
    if (!c) { say("SANDIK ACILAMADI"); return; }
    open_ch = (int)(c - chests); chest_cur = 0; state = ST_CHEST;
    snd_at(SN_CHEST, x + .5f, y + .5f, z + .5f, 0.9f, 1.0f);
}
static void chest_move(int one) { /* imlecteki yigini (veya bir tanesini) diger tarafa aktarir */
    if (open_ch < 0) return;
    Chest *c = &chests[open_ch];
    Slot *s = chest_cur < 27 ? &c->s[chest_cur] : &inv[vis_to_slot(chest_cur - 27)];
    if (!s->id || !s->n) return;
    int n = one ? 1 : s->n, left = n;
    if (chest_cur < 27) { add_d = s->d; left = add_item(s->id, n); }
    else {
        int mx = maxs(s->id);
        for (int i = 0; i < 27 && left > 0; i++)
            if (c->s[i].id == s->id && c->s[i].n < mx) { int t = mx - c->s[i].n; if (t > left) t = left; c->s[i].n += t; left -= t; }
        for (int i = 0; i < 27 && left > 0; i++)
            if (!c->s[i].id) { int t = left > mx ? mx : left; c->s[i] = *s; c->s[i].n = t; left -= t; }
    }
    if (left == n) { say(chest_cur < 27 ? "ENVANTER DOLU" : "SANDIK DOLU"); return; }
    s->n -= n - left;
    if (!s->n) memset(s, 0, sizeof(*s));
    snd(SN_PICK, 0.45f, 1.1f);
}
static float fb_hx(void);
static float fb_hz(void);
static float fb_gy(void);
static void hurt_mob(Mob *m, float dmg, float kx, float kz, float kb) {
    float l = sqrtf(kx * kx + kz * kz) + 0.001f;
    m->hp -= dmg; m->hurt = 0.2f; m->stun = 0.12f; m->panic = 3.0f; m->windup = 0; m->memory = 8.0f; m->lx = pl.x; m->lz = pl.z;
    m->e.vx = kx / l * kb; m->e.vz = kz / l * kb; m->e.vy = 2.0f;
    snd_at(SN_HIT, m->e.x, m->e.y + 0.5f, m->e.z, 0.7f, 1.2f);
    if (m->hp <= 0) mob_die(m);
}
static void arrow_add(float dx, float dy, float dz, int req, int charged, float speed, float dmg, int bone) {
    for (int i = 0; i < MAXARROW; i++) {
        Arrow *a = &arrows[i];
        if (a->on) continue;
        memset(a, 0, sizeof(*a));
        a->on = 1; a->req = req; a->charged = charged; a->breaks = charged ? 3 : 0; a->dmg = dmg; a->bone = bone;
        a->x = pl.x + dx * 0.6f; a->y = pl.y + eyeH - 0.1f + dy * 0.6f; a->z = pl.z + dz * 0.6f;
        a->vx = dx * speed; a->vy = dy * speed; a->vz = dz * speed; a->life = 4.0f;
        return;
    }
}
static void bow_shoot(int req, float t) {
    float p = clampf(t, 0.15f, 1.0f), dx, dy, dz;
    int charged = req && t >= 5.0f, n = req && !charged ? 3 : 1; /* reqiem oku: uc ok birden */
    float dmg = charged ? 30.0f : (req ? 5.0f + 5.0f * p : 2.0f + 5.0f * p), speed = charged ? 45.0f : 14.0f + 22.0f * p;
    look_dir(&dx, &dy, &dz);
    for (int k = 0; k < n; k++) {
        float a = n == 3 ? (k - 1) * 0.09f : 0, c = cosf(a), sn_ = sinf(a);
        arrow_add(dx * c - dz * sn_, dy, dx * sn_ + dz * c, req, charged, speed, dmg, 0);
    }
    float bd = 0; int part_ = 0;
    int boss = devil_ray(40.0f, &bd, &part_) ? 2 : (boss_ray(40.0f, &bd) ? 1 : 0);
    if (boss) for (int i = 0; i < MAXARROW; i++) if (arrows[i].on && arrows[i].life >= 4.0f) { /* boss: ucus suresi sonra isabet */
        arrows[i].boss = boss; arrows[i].hand = part_; arrows[i].delay = bd / speed + 0.01f; break; }
    if (mode == 1) { /* tek atis = tek ok harcanir */
        u8 id = req ? REQARROW : ARROW;
        for (int i = 0; i < 36; i++) if (inv[i].id == id && inv[i].n) { if (--inv[i].n == 0) inv[i].id = 0; break; }
    }
    snd(SN_CLOTH, 1.0f, charged ? 0.5f : 1.7f);
    if (charged) snd(SN_BOOM, 0.7f, 1.6f);
}
static void bone_shoot(void) { /* KEMIK KILICI sarji: karsina uc kemik firlatir */
    float dx, dy, dz, dmg = mode == 0 ? 10.0f : 4.0f, speed = 30.0f;
    look_dir(&dx, &dy, &dz);
    for (int k = 0; k < 3; k++) {
        float a = (k - 1) * 0.11f, c = cosf(a), sn_ = sinf(a);
        arrow_add(dx * c - dz * sn_, dy, dx * sn_ + dz * c, 0, 0, speed, dmg, 1);
    }
    float bd = 0; int part_ = 0;
    int boss = devil_ray(40.0f, &bd, &part_) ? 2 : (boss_ray(40.0f, &bd) ? 1 : 0);
    if (boss) for (int i = 0; i < MAXARROW; i++) if (arrows[i].on && arrows[i].bone && arrows[i].life >= 4.0f) { /* boss: ucus suresi sonra isabet */
        arrows[i].boss = boss; arrows[i].hand = part_; arrows[i].delay = bd / speed + 0.01f; break;
    }
    if (mode == 1) wear(2);
    snd(SN_CLOTH, 1.0f, 1.1f); snd(SN_HIT, 0.5f, 1.8f);
}
static void ranged_update(float dt) {
    for (int i = 0; i < MAXARROW; i++) {
        Arrow *a = &arrows[i];
        if (!a->on) continue;
        a->life -= dt;
        if (a->life <= 0) { a->on = 0; continue; }
        if (a->boss) {
            a->delay -= dt;
            if (a->delay <= 0) { if (a->boss == 2) devil_hit(a->hand, a->dmg); else boss_hit(a->dmg); a->on = 0; continue; }
        }
        if (!a->charged) a->vy -= 9.0f * dt;
        float sp = sqrtf(a->vx * a->vx + a->vy * a->vy + a->vz * a->vz);
        int steps = (int)(sp * dt / 0.3f) + 1;
        for (int s = 0; s < steps && a->on; s++) {
            a->x += a->vx * dt / steps; a->y += a->vy * dt / steps; a->z += a->vz * dt / steps;
            for (int j = 0; j < MAXMOB; j++) {
                Mob *m = &mobs[j];
                if (!m->alive || fabsf(a->x - m->e.x) > 0.55f || fabsf(a->z - m->e.z) > 0.55f || a->y < m->e.y || a->y > m->e.y + mob_h(m->type) + 0.15f) continue;
                hurt_mob(m, a->dmg, a->vx, a->vz, a->charged ? 10.0f : 4.0f);
                if (!a->charged) a->on = 0;
                break;
            }
            if (fbs.state == FS_FIGHT && cur_dim == 1) {
                float ox = a->x - fb_hx(), oz = a->z - fb_hz();
                if (ox * ox + oz * oz < 3.4f * 3.4f && a->y > fb_gy() + 2.1f && a->y < fb_gy() + 19.0f) { founder_hit(a->dmg); a->on = 0; }
            }
            if (a->on) sd_arrow(a); /* Kum Dinozoru: govde ya da gogus boslugu */
            if (a->on) yt_arrow(a); /* Yeti ve kardan adamlar */
            int x = (int)floorf(a->x), y = (int)floorf(a->y), z = (int)floorf(a->z);
            u8 b = gb(x, y, z);
            if (a->on && solid_b(b)) {
                yt_noise(x, y, z, 5.0f); /* yetinin evine saplanan ok onu uyandirir */
                if (a->breaks > 0 && BI[b].h >= 0 && !is_chest(b) && b != SPAWNER) {
                    sb(x, y, z, AIR); a->breaks--;
                    snd_at(SN_BOOM, a->x, a->y, a->z, 0.5f, 1.9f);
                    if (!a->breaks) a->on = 0;
                } else a->on = 0;
            }
        }
    }
}
static void devil_powers(u32 pr) {
    float dx, dy, dz; look_dir(&dx, &dy, &dz);
    if ((pr & PSP_CTRL_RTRIGGER) && dhT < 0 && dsT < 0 && dpCdR <= 0) { /* el firlat */
        dhT = 0; dhHit = 0; dhX = pl.x + dx; dhY = pl.y + eyeH - 0.4f + dy; dhZ = pl.z + dz;
        dhVX = dx * 24; dhVY = dy * 24; dhVZ = dz * 24; dhYaw = yaw;
        snd(SN_ROAR, 0.6f, 1.4f);
    }
    if ((pr & PSP_CTRL_LTRIGGER) && dsT < 0 && dhT < 0 && dpCdL <= 0) { /* nisan alinan yere vur */
        Ray r = cast(16.0f);
        float d = r.hit ? r.dist : 8.0f;
        dsX = pl.x + dx * d; dsZ = pl.z + dz * d; dsY = pl.y + eyeH + dy * d;
        int y = (int)floorf(dsY) + 1;
        while (y > 1 && !solid_b(gb((int)floorf(dsX), y - 1, (int)floorf(dsZ)))) y--;
        dsY = (float)y; dsT = 0; dpCdL = 1.8f;
        snd(SN_RUMBLE, 0.8f, 1.4f);
    }
}
static void devil_powers_update(float dt) {
    if (dpCdR > 0) dpCdR -= dt;
    if (dpCdL > 0) dpCdL -= dt;
    if (dhT >= 0) {
        dhT += dt;
        if (dhT < 0.8f) { dhX += dhVX * dt; dhY += dhVY * dt; dhZ += dhVZ * dt; }
        else { /* geri doner */
            float ox = pl.x - dhX, oy = pl.y + 1.0f - dhY, oz = pl.z - dhZ, d = sqrtf(ox * ox + oy * oy + oz * oz) + 0.001f;
            dhX += ox / d * 32 * dt; dhY += oy / d * 32 * dt; dhZ += oz / d * 32 * dt;
            if (d < 1.5f || dhT > 3.0f) { dhT = -1; dpCdR = 0.25f; }
        }
        if (dhT >= 0 && dhT < 0.8f && solid_b(gb((int)floorf(dhX), (int)floorf(dhY), (int)floorf(dhZ)))) { dhT = 0.8f; snd_at(SN_BOOM, dhX, dhY, dhZ, 0.6f, 1.5f); }
        for (int i = 0; i < MAXMOB && dhT >= 0; i++) {
            Mob *m = &mobs[i];
            if (!m->alive || (dhHit & (1u << i))) continue;
            float ox = m->e.x - dhX, oy = m->e.y + 0.9f - dhY, oz = m->e.z - dhZ;
            if (ox * ox + oy * oy + oz * oz < 1.8f * 1.8f) { dhHit |= 1u << i; hurt_mob(m, 14.0f, dhVX, dhVZ, 10.0f); }
        }
        if (dhT >= 0 && fbs.state == FS_FIGHT && cur_dim == 1 && !(dhHit & (1u << 31))) {
            float ox = dhX - fb_hx(), oz = dhZ - fb_hz();
            if (ox * ox + oz * oz < 16.0f) { dhHit |= 1u << 31; founder_hit(14.0f); }
        }
    }
    if (dsT >= 0) {
        float before = dsT; dsT += dt;
        if (before < 0.4f && dsT >= 0.4f) { /* carpma */
            for (int i = 0; i < MAXMOB; i++) {
                Mob *m = &mobs[i];
                float ox = m->e.x - dsX, oz = m->e.z - dsZ;
                if (m->alive && ox * ox + oz * oz < 25.0f && fabsf(m->e.y - dsY) < 3.0f) { hurt_mob(m, 18.0f, ox, oz, 9.0f); m->e.vy = 8.0f; }
            }
            for (int bx = -1; bx <= 1; bx++) for (int bz = -1; bz <= 1; bz++) { /* kucuk krater: yalnizca toprak / kum / tas */
                int x = (int)floorf(dsX) + bx, y = (int)dsY - 1, z = (int)floorf(dsZ) + bz;
                u8 b = gb(x, y, z);
                if (y > 1 && (b == GRASS || b == DIRT || b == SAND || b == STONE || b == GRAVEL || b == SNOW)) sb(x, y, z, AIR);
            }
            if (fbs.state == FS_FIGHT && cur_dim == 1 && fabsf(dsX - fb_hx()) < 6.0f && fabsf(dsZ - fb_hz()) < 6.0f) founder_hit(18.0f);
            fin.shake = 0.8f; fin.rumbleT = 0.3f;
            snd(SN_BOOM, 1.0f, 0.7f);
        }
        if (dsT > 1.1f) { dsT = -1; fin.shake = 0; }
    }
}
static void use_up_hand(void) { if (mode == 1 && --inv[hot].n == 0) inv[hot].id = 0; }
static void place_block(const Ray *r) {
    u8 id = inv[hot].id;
    int x = r->px, y = r->py, z = r->pz;
    yt_noise(x, y, z, 1.0f);
    if (gb(r->x, r->y, r->z) == TALLGRASS && id != TALLGRASS) { x = r->x; y = r->y; z = r->z; } /* cimin yerine koy */
    u8 pb = gb(x, y, z);
#define REPL(b) ((b) == AIR || is_water(b) || (b) == FIRE || is_plant(b))
    if (is_bed(id)) { /* iki blokluk yatak: bakis yonune dogru uzanir */
        int dir = look_dir4();
        int hx = x + BDX[dir], hz = z + BDZ[dir];
        u8 hb = gb(hx, y, hz);
        int free_ = inb(x, y, z) && inb(hx, y, hz) && REPL(pb) && REPL(hb);
        if (!free_ || !solid_b(gb(x, y - 1, z)) || !solid_b(gb(hx, y - 1, hz))) { say("YATAK ICIN 2 BLOKLUK DUZ YER GEREKLI"); return; }
        if (body_in(&pl, 0.3f, 1.8f, x, y, z, BED) || body_in(&pl, 0.3f, 1.8f, hx, y, hz, BED)) return;
        sb(x, y, z, BED + dir); sb(hx, y, hz, BED + 4 + dir);
        useLock = 1;
    } else if (is_door(id)) {
        int dir = look_dir4();
        if (!inb(x, y + 1, z) || !REPL(pb) || !REPL(gb(x, y + 1, z)) || !solid_b(gb(x, y - 1, z)) || partial_b(gb(x, y - 1, z))) { say("KAPI ICIN SAGLAM ZEMIN GEREKLI"); useLock = 1; return; }
        if (body_in(&pl, 0.3f, 1.8f, x, y, z, DOOR + dir) || body_in(&pl, 0.3f, 1.8f, x, y + 1, z, DOOR + 8 + dir)) return;
        sb(x, y, z, DOOR + dir); sb(x, y + 1, z, DOOR + 8 + dir);
        useLock = 1;
    } else {
        u8 put = is_chest(id) ? CHEST + look_dir4() : (is_stair(id) ? stair_id(stair_mat(id), look_dir4()) : id);
        int ok = inb(x, y, z) && pb != put && REPL(pb) && !(solid_b(put) && body_in(&pl, 0.3f, 1.8f, x, y, z, put));
        if (is_plant(put) && (is_water(pb) || !can_stay(put, gb(x, y - 1, z)))) ok = 0;
        if (!ok) return;
        if (is_chest(put) && !chest_new(x, y, z)) { say("COK FAZLA SANDIK VAR"); useLock = 1; return; }
        if (put == FIRE) set_fire(x, y, z); else sb(x, y, z, put);
    }
#undef REPL
    snd_at(mat_snd(id), x + .5f, y + .5f, z + .5f, 0.7f, 0.8f);
    snd_at(SN_PLACE, x + .5f, y + .5f, z + .5f, 0.6f, 1.0f);
    boss_noise(0.6f); /* blok koymak ses cikarir */
    use_up_hand();
}
/* elde tutulan esyanin dunyada kullanimi (capa, tohum, kova). 1: L islendi */
static int use_item(const Ray *r, u32 B, u32 pr) {
    u8 id = inv[hot].id;
    u8 tb = r->hit ? gb(r->x, r->y, r->z) : AIR;
    int press = (pr & PSP_CTRL_LTRIGGER) != 0;
    if (id == HOE) {
        if (!press || !r->hit) return 1;
        int y = r->y;
        if (is_plant(tb) && !is_crop(tb)) y--;
        u8 g = gb(r->x, y, r->z), up = gb(r->x, y + 1, r->z);
        if ((g == GRASS || g == DIRT || g == MOSS) && (up == AIR || up == TALLGRASS)) {
            if (up == TALLGRASS) { plant_drop(r->x, y + 1, r->z, up); sb(r->x, y + 1, r->z, AIR); }
            sb(r->x, y, r->z, farm_wet(r->x, y, r->z) ? FARM_WET : FARM);
            spawn_particles(r->x, y, r->z, DIRT);
            snd_at(SN_SAND, r->x + .5f, y + 1.0f, r->z + .5f, 0.9f, 0.8f);
            wear(1);
        }
        return 1;
    }
    if ((id == SEEDS || id == CARROTI) && r->hit && is_farm(tb)) { /* L basili: sirayla ek */
        if ((B & PSP_CTRL_LTRIGGER) && !useLock && placecd <= 0 && gb(r->x, r->y + 1, r->z) == AIR) {
            placecd = 0.22f;
            sb(r->x, r->y + 1, r->z, id == SEEDS ? WHEAT : CARROT);
            snd_at(SN_GRASS, r->x + .5f, r->y + 1.0f, r->z + .5f, 0.7f, 1.3f);
            use_up_hand();
        }
        return 1;
    }
    if (id == SEEDS) { if (press) say("TOHUM TARLAYA EKILIR (CAPA KULLAN)"); return 1; }
    if (id == BUCKET) {
        if (!press) return 1;
        Ray w = cast_ex(5.0f, 1);
        if (w.hit && gb(w.x, w.y, w.z) == WATER) {
            sb(w.x, w.y, w.z, AIR);
            inv[hot].id = WBUCKET;
            snd_at(SN_SPLASH, w.x + .5f, w.y + .5f, w.z + .5f, 0.8f, 1.3f);
        }
        return 1;
    }
    if (id == WBUCKET) {
        if (!press || !r->hit) return 1;
        int x = r->px, y = r->py, z = r->pz;
        if (is_plant(tb)) { x = r->x; y = r->y; z = r->z; }
        u8 b = gb(x, y, z);
        if (inb(x, y, z) && b != WATER && (water_replaces(b) || is_water(b))) {
            if (is_plant(b)) plant_drop(x, y, z, b);
            sb(x, y, z, WATER);
            if (mode == 1) inv[hot].id = BUCKET;
            snd_at(SN_SPLASH, x + .5f, y + .5f, z + .5f, 0.8f, 1.0f);
        }
        return 1;
    }
    return 0;
}
/* SELECT + O: bakilan blogu ele al (farenin orta tusu gibi) */
static void pick_block(void) {
    Ray r = cast(5.0f);
    if (!r.hit) return;
    u8 id = gb(r.x, r.y, r.z);
    if (id == AIR || is_hidden(id)) return;
    if (is_bed(id)) id = BED;
    else if (is_door(id)) id = DOOR;
    else if (is_chest(id)) id = CHEST;
    else if (is_stair(id)) id = stair_id(stair_mat(id), 0);
    else if (is_water(id)) id = WBUCKET;
    else if (id == WHEAT || (id > WHEAT && id <= WHEAT_LAST)) id = SEEDS;
    else if (id >= CARROT && id <= CARROT_LAST) id = CARROTI;
    else if (id == FARM_WET) id = FARM;

    int slot = -1;
    for (int i = 0; i < 9 && slot < 0; i++) if (inv[i].id == id) slot = i;
    if (slot >= 0) hot = slot; /* zaten alt barda */
    else {
        int to = hot;
        if (inv[hot].id)
            for (int i = 0; i < 9; i++) if (!inv[i].id) { to = i; break; }
        if (mode == 0) { /* yaratici: dogrudan ver */
            inv[to].id = id; inv[to].n = maxs(id); inv[to].d = 0;
        } else { /* hayatta kalma: yalnizca envanterde varsa getir */
            int from = -1;
            for (int i = 9; i < 36 && from < 0; i++) if (inv[i].id == id) from = i;
            if (from < 0) return;
            Slot t = inv[to]; inv[to] = inv[from]; inv[from] = t;
        }
        hot = to;
    }
    nameT = 1.5f; /* blok adi ekranda gorunsun */
    snd(SN_CLICK, 0.6f, 1.3f);
}

static int on_ice(const Ent *e) { return gb((int)floorf(e->x), (int)floorf(e->y - 0.1f), (int)floorf(e->z)) == ICE; }

static void update_player(float dt, const SceCtrlData *pad, u32 pr) {
    u32 B = pad->Buttons;
    float sx = (pad->Lx - 128) / 128.0f, sy = (pad->Ly - 128) / 128.0f;
    if (fabsf(sx) < 0.2f) sx = 0;
    if (fabsf(sy) < 0.2f) sy = 0;
    if (!(B & PSP_CTRL_SELECT)) {
        float ls = (1.4f + lookSens * 0.35f) * dt;
        if (B & PSP_CTRL_TRIANGLE) pitch += ls;
        if (B & PSP_CTRL_CROSS) pitch -= ls;
        if (B & PSP_CTRL_SQUARE) yaw += ls;
        if (B & PSP_CTRL_CIRCLE) yaw -= ls;
        pitch = clampf(pitch, -1.5f, 1.5f);
    }
    if (pr & PSP_CTRL_LEFT) { hot = (hot + 8) % 9; nameT = 1.5f; }
    if ((pr & PSP_CTRL_RIGHT) && !(devil_form && dmode)) { hot = (hot + 1) % 9; nameT = 1.5f; }
    if (devil_form) { if (pr & PSP_CTRL_UP) { dmode = !dmode; nameT = 0; snd(SN_PORTAL, 0.5f, dmode ? 0.7f : 1.6f); } }
    else if (pr & PSP_CTRL_UP) sprint = !sprint;
    /* analogu iki kez ileri it: kos; ileri birakilinca biter */
    int fwd = fwdHeld ? sy < -0.3f : sy < -0.6f;
    if (fwd && !fwdHeld) { if (gt - fwdTap < 0.4f) sprint = 1; fwdTap = gt; }
    if (!fwd && fwdHeld) sprint = 0;
    fwdHeld = fwd;
    if (pr & PSP_CTRL_START) {
        if ((mode == 0 || can_fly) && gt - lastStart < 0.3f) { flying = !flying; pl.vy = 0; say(flying ? "UCUS ACIK" : "UCUS KAPALI"); }
        lastStart = gt;
    }
    if (flying) sneak_on = 0; /* ucarken ASAGI basili tutularak alcalinir */
    else if (pr & PSP_CTRL_DOWN) sneak_on = !sneak_on; /* egilme: bas ac, tekrar bas kapat */
    sneak = sneak_on && !flying;
    if (!(B & PSP_CTRL_LTRIGGER)) useLock = 0;
    eyeH += ((yt_seated() ? 1.05f : (sneak ? 1.27f : 1.62f)) - eyeH) * clampf(12 * dt, 0, 1);
    int inw = in_water(pl.x, pl.y + 0.3f, pl.z);
    headW = in_water(pl.x, pl.y + eyeH, pl.z);
    int inl = in_lava(pl.x, pl.y + 0.3f, pl.z) || in_lava(pl.x, pl.y + 1.0f, pl.z); /* lavda yuzulur ve yanilir */
    headL = in_lava(pl.x, pl.y + eyeH, pl.z);
    if (inl) inw = 1;
    float mag = clampf(sqrtf(sx * sx + sy * sy), 0, 1);
    if (mag < 0.1f) sprint = 0;
    if (sneak || (mode == 1 && food <= 6)) sprint = 0;
    fovAdd += ((sprint ? 9.0f : 0.0f) - fovAdd) * clampf(8 * dt, 0, 1);
    float fx = -sinf(yaw), fz = -cosf(yaw), rx = cosf(yaw), rz = -sinf(yaw);
    float wx = fx * (-sy) + rx * sx, wz = fz * (-sy) + rz * sx;
    float wl = sqrtf(wx * wx + wz * wz);
    if (wl > 0) { wx /= wl; wz /= wl; }
    float speed = 4.3f;
    if (sprint) speed = 5.8f;
    if (sneak) speed = 1.3f;
    if (inw) speed = 2.6f;
    if (inl) speed = 1.5f;
    if (flying) speed = sprint ? 18.0f : 11.0f;
    static int icy; /* son basilan zemin buz mu (ziplarken de hiz korunur) */
    if (flying || inw) icy = 0;
    else if (pl.ground) icy = on_ice(&pl);
    float k = flying ? 8 : (icy ? (pl.ground ? 1.2f : 0.8f) : (pl.ground ? 14 : 4));
    float a = clampf(k * dt, 0, 1);
    float flx = 0, flz = 0;
    if (!flying) water_flow(pl.x, pl.y + 0.1f, pl.z, &flx, &flz); /* akinti surukler */
    pl.vx += (wx * speed * mag + flx * 1.7f - pl.vx) * a;
    pl.vz += (wz * speed * mag + flz * 1.7f - pl.vz) * a;
    if (sneak && pl.ground && !inw) { /* comelirken kenardan dusme */
        if (!box_hit(pl.x + pl.vx * dt, pl.y - 0.5f, pl.z, 0.3f, 0.0f)) pl.vx = 0;
        if (!box_hit(pl.x, pl.y - 0.5f, pl.z + pl.vz * dt, 0.3f, 0.0f)) pl.vz = 0;
    }
    int jump = (B & PSP_CTRL_START) != 0;
    if (autoJump && !jump && !flying && !inw && !sneak && pl.ground && mag > 0.4f) { /* tek blokluk basamak */
        float ax = pl.x + wx * 0.45f, az = pl.z + wz * 0.45f;
        if (box_hit(ax, pl.y + 0.05f, az, 0.3f, 0.9f) && !box_hit(ax, pl.y + 1.05f, az, 0.3f, 1.8f) &&
            !box_hit(pl.x, pl.y + 1.05f, pl.z, 0.3f, 1.8f)) jump = 1;
    }
    if (flying) {
        pl.vy = jump ? 7 : ((B & PSP_CTRL_DOWN) ? -7 : 0);
    } else if (inw) {
        pl.vy -= 5 * dt;
        if (jump) pl.vy += 20 * dt;
        if (jump && !headW) pl.vy = fmaxf(pl.vy, 5.5f);
        pl.vy = clampf(pl.vy, -3, 5.5f);
    } else {
        pl.vy -= 28 * dt;
        { float vmin = (fin.softland || ylide) ? -12.0f : -40.0f; if (pl.vy < vmin) pl.vy = vmin; } /* VOID'e dusus / coken salon: yumusak inis */
        if (jump && pl.ground) { pl.vy = 8.5f; exh += sprint ? 0.2f : 0.05f; boss_noise(0.6f); }
    }
    if (!(devil_form && dmode)) dashChg = 0;
    if (dashT > 0) {
        dashT -= dt;
        pl.vx = dashVX; pl.vy = dashVY; pl.vz = dashVZ;
        float nx = pl.x + dashVX * fmaxf(dt, 0.02f), nz = pl.z + dashVZ * fmaxf(dt, 0.02f);
        if (box_hit(nx, pl.y + 0.05f, nz, 0.3f, 1.8f) && !box_hit(nx, pl.y + 1.05f, nz, 0.3f, 1.8f) && !box_hit(pl.x, pl.y + 1.05f, pl.z, 0.3f, 1.8f)) pl.y += 1.02f;
        float l = 1.0f / 24.0f, ex = pl.x + dashVX * l, ey = pl.y + 1.0f + dashVY * l, ez = pl.z + dashVZ * l; /* 1 blok onu */
        for (int i = 0; i < MAXMOB && mouthT < 0; i++) {
            Mob *m = &mobs[i];
            float ox = m->e.x - ex, oy = m->e.y + mob_h(m->type) * 0.5f - ey, oz = m->e.z - ez;
            if (!m->alive || ox * ox + oz * oz > 1.7f * 1.7f || fabsf(oy) > 1.8f) continue;
            m->alive = 0; mouthType = m->type; mouthT = 0; biteT = 0.35f; /* kapildi: agizda */
            dashT = 0;
            snd(SN_HIT, 1.0f, 0.5f); snd(SN_ROAR, 0.7f, 1.6f);
        }
        if (dashT <= 0) { dashT = 0; pl.vx *= 0.15f; pl.vy = 0; pl.vz *= 0.15f; }
    } else if (pl.ground || flying) dashAir = 0;
    if (mouthT >= 0) { /* once agizda cirpinir, sonra cignenip sindirilir: toplam 1 kalp */
        float before = mouthT; mouthT += dt;
        for (int c = 0; c < 2; c++) {
            float at = 1.4f + c * 0.8f;
            if (before < at && mouthT >= at) { hp += 1; if (hp > 20) hp = 20; biteT = 0.35f; snd(SN_BURP, 0.9f, 0.8f + c * 0.25f); }
        }
        if (mouthT >= 2.6f) mouthT = -1;
    }
    if (biteT > 0) biteT -= dt;
    int was = pl.ground;
    int gnd = 0; /* ground bayragi iki alt adimda da korunmali (zipla hatasi) */
    for (int i = 0; i < 2; i++) { phys_move(&pl, 0.3f, 1.8f, dt * 0.5f); gnd |= pl.ground; }
    pl.ground = gnd;
    unstick(&pl, 0.3f, 1.8f);
    pl.x = clampf(pl.x, 0.31f, WX - 0.31f); pl.z = clampf(pl.z, 0.31f, WZ - 0.31f);
    if (pl.y > 120) pl.y = 120;
    /* dunyanin disi (y < 0) kati sayilir: oyuncu en altta gorunmez bir zemine (y = 0) iner */
    if (cur_dim == 3 && eon.phase >= 2 && pl.y < 6.0f) { pl.y = 6.0f; if (pl.vy < 0) pl.vy = 0; } /* cekirdek senden ayrildi: artik kacis yok */
    int bottom = pl.y < 0.5f && (cur_dim == 3 || (cur_dim == 1 && fin.stage == 2));
    if (pl.ground && !was && mode == 1 && !flying && !inw && !bottom && !dashAir && pl.impact < -13) hurt((-pl.impact - 13) * 0.7f);
    if (bottom && cur_dim == 3) { if (devil_beaten) void_kill(); else void_exit(); return; } /* Seytan yenilmediyse: yeryuzune donersin; yenildiyse OLURSUN (yaratici modda da) */
    if (pl.y < -20 && !(cur_dim == 1 && fin.stage == 2)) { pl.x = spawnx; pl.y = spawny; pl.z = spawnz; hurt(4); }
    if (inw && !wasInWater && pl.vy < -2.0f) snd(SN_SPLASH, 0.7f, 1.0f);
    wasInWater = inw;
    /* hayatta kalma */
    if (inv_t > 0) inv_t -= dt;
    if (mode == 1) {
        if (headW) {
            airt -= dt;
            if (airt <= 0) { airt = 0; drownT += dt; if (drownT >= 1.0f) { drownT = 0; hurt(2); } }
        } else { airt = fminf(10, airt + dt * 4); drownT = 0; }
        if (inl) { lavaT -= dt; if (lavaT <= 0) { lavaT = 0.4f; hurt(3); } } else lavaT = 0; /* lav yakar */
        /* kaktus batar */
        cactusT -= dt;
        if (cactusT <= 0) {
            int hit = 0;
            for (int yy = (int)floorf(pl.y - 0.05f); yy <= (int)floorf(pl.y + 1.8f); yy++)
                for (int zz = (int)floorf(pl.z - 0.36f); zz <= (int)floorf(pl.z + 0.36f); zz++)
                    for (int xx = (int)floorf(pl.x - 0.36f); xx <= (int)floorf(pl.x + 0.36f); xx++)
                        if (gb(xx, yy, zz) == CACTUS) hit = 1;
            if (pl.ground && !sneak && gb((int)floorf(pl.x), (int)floorf(pl.y - 0.1f), (int)floorf(pl.z)) == MAGMA) hit = 1;
            u8 eb = gb((int)floorf(pl.x), (int)floorf(pl.y + eyeH), (int)floorf(pl.z));
            if (solid_b(eb) && !partial_b(eb)) hit = 1; /* blok icinde bogulma */
            if (hit) { hurt(1); cactusT = 0.6f; }
        }
        /* aclik */
        if (sprint && pl.ground && mag > 0.1f) exh += sqrtf(pl.vx * pl.vx + pl.vz * pl.vz) * dt * 0.1f;
        if (exh >= 4) { exh -= 4; if (sat > 0) sat = fmaxf(0, sat - 1); else food = fmaxf(0, food - 1); }
        if (food >= 18 && hp < 20) { hp = fminf(20, hp + 0.25f * dt); exh += 1.5f * dt; starveT = 0; }
        else if (food <= 0) { starveT += dt; if (starveT >= 4) { starveT = 0; if (hp > 1) hurt(1); } }
        else starveT = 0;
    } else { hp = 20; airt = 10; food = 20; exh = 0; }
    /* kir / saldir / koy */
    atkcd -= dt; brkcd -= dt; placecd -= dt;
    /* el animasyonu: vurus, esya degistirme, yururken sallanma */
    if (devil_form && dmode) { /* guc modu: L / R esyalar yerine guclere gider */
        devil_powers(pr);
        if (!(B & PSP_CTRL_RIGHT)) { dashLock = 0; dashChg = 0; }
        else if (!(B & PSP_CTRL_SELECT) && !dashLock && dashT <= 0 && mouthT < 0) {
            if (dashChg == 0) snd(SN_RUMBLE, 0.6f, 1.6f);
            dashChg += dt;
            if (dashChg >= 1.0f) { /* sarj doldu: bakilan yone dumduz uc */
                float ax, ay, az; look_dir(&ax, &ay, &az);
                dashVX = ax * 24.0f; dashVY = ay * 24.0f; dashVZ = az * 24.0f;
                dashT = 0.7f; dashChg = 0; dashLock = 1; dashAir = 1;
                if (pl.ground && !box_hit(pl.x, pl.y + 0.6f, pl.z, 0.3f, 1.8f)) pl.y += 0.55f;
                snd(SN_ROAR, 1.0f, 1.2f);
            }
        }
        B &= ~(u32)(PSP_CTRL_LTRIGGER | PSP_CTRL_RTRIGGER); pr &= ~(u32)(PSP_CTRL_LTRIGGER | PSP_CTRL_RTRIGGER);
    }
    int sword = tool_kind(inv[hot].id) == 3;
    if (!sword) { cmb_t = -1; cmb_step = 0; cmb_queue = 0; }
    if (!sword && (B & PSP_CTRL_RTRIGGER) && swingP <= 0) swingP = 0.001f;
    if ((pr & PSP_CTRL_LTRIGGER) && swingP <= 0) swingP = 0.001f;
    if (swingP > 0) { swingP += dt / 0.30f; if (swingP >= 1) swingP = (!sword && (B & PSP_CTRL_RTRIGGER)) ? 0.001f : 0; }
    if (hot != lastHot || inv[hot].id != lastHotId) { lastHot = hot; lastHotId = inv[hot].id; equipT = 1; }
    equipT = fmaxf(0, equipT - dt * 4.5f);
    handSpd += ((pl.ground ? sqrtf(pl.vx * pl.vx + pl.vz * pl.vz) : 0) - handSpd) * clampf(10 * dt, 0, 1);
    bobT += handSpd * dt * 1.7f;
    if ((int)(bobT / PI) != stepN) { /* ayak sesi */
        stepN = (int)(bobT / PI);
        u8 under = gb((int)floorf(pl.x), (int)floorf(pl.y - 0.1f), (int)floorf(pl.z));
        if (pl.ground && handSpd > 1.0f && !sneak && under != AIR) {
            snd(mat_snd(under), 0.22f, 0.75f + rndf() * 0.15f);
            boss_noise(sprint ? 0.34f : 0.22f); /* comelerek yurumek sessizdir */
        }
    }
    Ray r = cast(5.0f);
    float md = 0;
    int mi = mob_ray(4.0f, &md);
    if (mi >= 0 && r.hit && md >= r.dist) mi = -1;
    mobTag = (mi >= 0 && mobs[mi].type == MOB_SHEERHA) ? "SHEERHA" : NULL;
    float bdist = 0; int bh = boss_ray(5.0f, &bdist); /* nisan alinan boss */
    if (bh && r.hit && bdist >= r.dist) bh = 0;
    if (bh && mi >= 0 && bdist >= md) bh = 0;
    if (bh) { mi = -1; mobTag = "KARA SHEERHA"; }
    float ddist = 0; int dwh = 0; int dh = devil_ray(6.0f, &ddist, &dwh); /* nisan alinan Kara Seytan eli */
    if (dh && r.hit && ddist >= r.dist) dh = 0;
    if (dh && mi >= 0 && ddist >= md) dh = 0;
    if (dh) { mi = -1; bh = 0; mobTag = "KARA SEYTAN"; }
    float fdist = 0; int fh = founder_target(r.hit, r.x, r.y, r.z, r.dist, &fdist); /* nisan alinan Kurucu Baba (heykel / sac) */
    if (fh && mi >= 0 && fdist >= md) fh = 0;
    if (fh) { mi = -1; bh = 0; dh = 0; mobTag = "KURUCU BABA"; }
    float sdist = 0; int sdh = sd_target(&sdist); /* nisan alinan Kum Dinozoru */
    if (sdh && r.hit && sdist >= r.dist) sdh = 0;
    if (sdh && mi >= 0 && sdist >= md) sdh = 0;
    if (sdh) { mi = -1; bh = 0; dh = 0; fh = 0; mobTag = "KUM DINOZORU"; }
    float ytd = 0; int yth = yt_target(&ytd); /* nisan alinan Yeti / kardan adam */
    if (yth && r.hit && ytd >= r.dist) yth = 0;
    if (yth && mi >= 0 && ytd >= md) yth = 0;
    if (yth) { mi = -1; bh = 0; dh = 0; fh = 0; sdh = 0; mobTag = "YETI"; }
    if (sword) {
        int target = yth || sdh || fh || dh || bh || mi >= 0;
        int held = (B & PSP_CTRL_RTRIGGER) != 0;
        int bone = inv[hot].id == BONESWORD;
        if (bone) { /* KEMIK KILICI: kisa basma = normal vurus (yavaslatir); kisa sure basili tutup birakma = kemik firlatir */
            if (held && cmb_t < 0) {
                float before = boneT; boneT += dt;
                if (before < BONE_CHARGE && boneT >= BONE_CHARGE) snd(SN_CLOTH, 0.8f, 2.2f); /* sarj hazir */
            } else if (!held && boneT > 0) {
                if (boneT >= BONE_CHARGE) { bone_shoot(); cmb_rest = 0.3f; } else cmb_queue = 1;
                boneT = 0;
            }
            held = 0; /* basili tutmak otomatik vurus baslatmaz */
        } else boneT = 0;
        cmb_rest -= dt;
        if (cmb_t < 0 && cmb_win > 0) { cmb_win -= dt; if (cmb_win <= 0) cmb_step = 0; }
        if (cmb_t >= 0 && (pr & PSP_CTRL_RTRIGGER) && !bone) cmb_queue = 1;
        if (cmb_t < 0 && cmb_rest <= 0 && (cmb_queue || (held && (target || !r.hit)))) {
            cmb_t = 0; cmb_hit = 0; cmb_queue = 0; swingP = 0; cmb_from = shp;
            snd(SN_CLOTH, 0.7f, cmb_step == 2 ? 0.8f : (cmb_step == 1 ? 1.9f : 1.5f)); /* savurma sesi */
        }
        if (cmb_t >= 0) {
            cmb_t += dt / CMB_DUR[cmb_step];
            int parry = dh && dwh == 2 && dev.hs == HS_FLY; /* ucan kafayi savusturma: beklemeden */
            if (!cmb_hit && (cmb_t >= CMB_IMP[cmb_step] || parry) && target) {
                float mul = CMB_MUL[cmb_step], dmg = (mode == 0 ? 12.0f : weapon_damage()) * mul;
                cmb_hit = 1;
                if (yth) yt_hit(dmg);
                else if (sdh) sd_hit(dmg);
                else if (fh) founder_hit(dmg);
                else if (dh) devil_hit(dwh, dmg);
                else if (bh) boss_hit(dmg);
                else attack_mob(&mobs[mi], mul, cmb_step == 2);
                if (cmb_step == 2) snd(SN_HIT, 1.0f, 0.6f); /* agir vurus */
                if (mode == 1) { exh += 0.1f; if (tool_kind(inv[hot].id) == 3) wear(1); }
            }
            if (cmb_t >= 1) {
                if (cmb_step == 2) cmb_rest = 0.18f; /* agir vurustan sonra toparlanma */
                cmb_step = (cmb_step + 1) % 3; cmb_t = -1; cmb_win = 0.6f;
            }
        }
        if (target || cmb_t >= 0) { brk_p = 0; brk_x = -1; }
        else if (held && r.hit && swingP <= 0) swingP = 0.001f; /* kilicla blok kirma */
    }
    if (sword) sword_pose_step(dt);
    else { shp = SP_REST; cmb_from = SP_REST; trl_n = 0; boneT = 0; }
    { /* ---- yay ve doner bicak ---- */
        u8 w = inv[hot].id;
        int held = (B & PSP_CTRL_RTRIGGER) != 0;
        if (w == BOW) {
            int req = mode == 0 || count_item(REQARROW) > 0, have = req || count_item(ARROW) > 0;
            if (held && have) {
                if (bowT == 0) snd(SN_CLOTH, 0.5f, 0.7f);
                float before = bowT; bowT += dt;
                if (req && before < 5.0f && bowT >= 5.0f) snd(SN_PORTAL, 0.9f, 1.8f); /* sarj hazir */
            } else if (bowT > 0.15f && have) { bow_shoot(req, bowT); bowT = 0; }
            else bowT = 0;
        } else bowT = 0;
        spinning = w == SPINNER && held;
        if (spinning) {
            spinA += dt * 20.0f; spinCd -= dt;
            if (spinCd <= 0) { /* her 0.25 sn'de cevredeki herkese: en zayif kilictan az */
                spinCd = 0.25f;
                snd(SN_CLOTH, 0.35f, 2.0f);
                for (int i = 0; i < MAXMOB; i++) {
                    Mob *m = &mobs[i];
                    float ox = m->e.x - pl.x, oy = m->e.y - pl.y, oz = m->e.z - pl.z;
                    if (m->alive && ox * ox + oz * oz < 2.9f * 2.9f && fabsf(oy) < 2.0f) hurt_mob(m, mode == 0 ? 10.0f : 1.5f, ox, oz, 1.5f);
                }
                if (yth) yt_hit(1.5f); else if (sdh) sd_hit(1.5f); else if (fh) founder_hit(1.5f); else if (dh) devil_hit(dwh, 1.5f); else if (bh) boss_hit(1.5f);
            }
        } else spinCd = 0;
    }
    if (inv[hot].id == BOW || inv[hot].id == SPINNER) {
        brk_p = 0; brk_x = -1;
    } else if (sword && (inv[hot].id == BONESWORD || yth || sdh || fh || dh || bh || mi >= 0 || cmb_t >= 0)) {
        /* saldiri yukarida islendi */
    } else if (B & PSP_CTRL_RTRIGGER) { /* R: kir / saldir */
        if (yth) {
            brk_p = 0;
            if (atkcd <= 0) {
                atkcd = 0.45f; yt_hit(mode == 0 ? 12.0f : weapon_damage());
                if (mode == 1) { exh += 0.1f; if (tool_kind(inv[hot].id) >= 0) wear(tool_kind(inv[hot].id) == 3 ? 1 : 2); }
            }
        } else if (sdh) {
            brk_p = 0;
            if (atkcd <= 0) {
                atkcd = 0.45f; sd_hit(mode == 0 ? 12.0f : weapon_damage());
                if (mode == 1) { exh += 0.1f; if (tool_kind(inv[hot].id) >= 0) wear(tool_kind(inv[hot].id) == 3 ? 1 : 2); }
            }
        } else if (fh) {
            brk_p = 0;
            if (atkcd <= 0) {
                atkcd = 0.45f; founder_hit(mode == 0 ? 12.0f : weapon_damage());
                if (mode == 1) { exh += 0.1f; if (tool_kind(inv[hot].id) >= 0) wear(tool_kind(inv[hot].id) == 3 ? 1 : 2); }
            }
        } else if (dh) {
            brk_p = 0;
            if (atkcd <= 0) {
                atkcd = 0.45f; devil_hit(dwh, mode == 0 ? 12.0f : weapon_damage());
                if (mode == 1) { exh += 0.1f; if (tool_kind(inv[hot].id) >= 0) wear(tool_kind(inv[hot].id) == 3 ? 1 : 2); }
            }
        } else if (bh) {
            brk_p = 0;
            if (atkcd <= 0) {
                atkcd = 0.45f; boss_hit(mode == 0 ? 12.0f : weapon_damage());
                if (mode == 1) { exh += 0.1f; if (tool_kind(inv[hot].id) >= 0) wear(tool_kind(inv[hot].id) == 3 ? 1 : 2); }
            }
        } else if (mi >= 0) {
            brk_p = 0;
            if (atkcd <= 0) { atkcd = 0.45f; attack_mob(&mobs[mi], 1.0f, 0); }
        } else if (r.hit && !unbreakable(gb(r.x, r.y, r.z))) {
            if (r.x != brk_x || r.y != brk_y || r.z != brk_z) { brk_x = r.x; brk_y = r.y; brk_z = r.z; brk_p = 0; }
            float need = mode == 0 ? 0 : break_time(gb(r.x, r.y, r.z));
            if (need <= 0) { if (brkcd <= 0) { do_break(r.x, r.y, r.z); brkcd = 0.22f; } }
            else {
                float before = brk_p;
                brk_p += dt;
                if ((int)(brk_p / 0.25f) != (int)(before / 0.25f)) snd_at(mat_snd(gb(r.x, r.y, r.z)), r.x + .5f, r.y + .5f, r.z + .5f, 0.35f, 1.25f);
                if (brk_p >= need) { do_break(r.x, r.y, r.z); brk_p = 0; }
            }
        } else brk_p = 0;
    } else { brk_p = 0; brk_x = -1; }

    u8 hid = inv[hot].id;
    u8 tb = r.hit ? gb(r.x, r.y, r.z) : AIR;
    hint = NULL;
    enum { A_NONE, A_SHEAR, A_GEM, A_BENCH, A_FURN, A_BED, A_CHEST, A_DOOR, A_FBOOK, A_DCORE, A_GIFT, A_YDOOR, A_WAKE } act = A_NONE;
    int sealed = cave.on && cur_dim == 0 && !mtn && !cave.state && r.hit;
    /* anahtar cekirdegi sunak tasina ya da onundeki zemine konur */
    int on_spot = sealed && (tb == ALTAR || (r.x == cave.x && r.y == cave.y - 1 && (r.z == cave.z + 4 || r.z == cave.z + 5)));
    if (yth && hid && yt_gift_ready()) { hint = "L: YETIYE HEDIYE VER"; act = A_GIFT; }
    else if (yth && yt_aim_bed()) { hint = "L: YETIYI UYANDIR"; act = A_WAKE; }
    else if (mi >= 0 && mobs[mi].type == MOB_SHEEP && hid == SHEARS) { hint = "L: KIRP"; act = A_SHEAR; }
    else if (hid == DCORE && cur_dim == 0 && !mtn && dz_on && gb(dz_x, dz_y, dz_z) != GLOW && fabsf(pl.x - dz_x) < 6 && fabsf(pl.z - dz_z) < 6) { hint = "L: CEKIRDEGI SUNAGA KOY"; act = A_DCORE; }
    else if (hid == FBOOK && fb_near && fb_ok && fbs.state == FS_IDLE) { hint = "L: KITABI DEGISTIR"; act = A_FBOOK; }
    else if (on_spot && hid == KEYCORE) { hint = "L: ANAHTAR CEKIRDEGINI TASIN ONUNE KOY"; act = A_GEM; }
    else if (sealed && tb == ALTAR) hint = "TASIN ONUNE ANAHTAR CEKIRDEGI KOY";
    else if (sealed && tb == SEAL) hint = "MUHURLU: TASA ANAHTAR CEKIRDEGI KOY";
    else if (!sneak && tb == WORKBENCH) { hint = "L: URETIM"; act = A_BENCH; }
    else if (!sneak && tb == FURNACE) { hint = "L: ERIT / PISIR"; act = A_FURN; }
    else if (!sneak && is_bed(tb)) { hint = "L: UYU"; act = A_BED; }
    else if (!sneak && is_chest(tb)) { hint = "L: SANDIK"; act = A_CHEST; }
    else if (!sneak && is_door(tb)) { hint = "L: KAPI"; act = A_DOOR; }
    else if (!sneak && r.hit && yt_isdoor(r.x, r.y, r.z)) { hint = "L: KAPI"; act = A_DOOR; }
    else if (!sneak && r.hit && yd_isdoor(r.x, r.y, r.z)) { hint = count_item(YKEY) ? "L: ANAHTARLA AC" : "KILITLI: ANAHTAR GEREKLI"; act = A_YDOOR; }
    if ((pr & PSP_CTRL_LTRIGGER) && act != A_NONE) { /* L: etkilesim */
        useLock = 1; eatT = 0;
        switch (act) {
        case A_SHEAR: shear_sheep(&mobs[mi]); break;
        case A_GEM: use_up_hand(); gate_start(); break;
        case A_DCORE: use_up_hand(); sb(dz_x, dz_y, dz_z, GLOW); dz_t = 0; snd(SN_RUMBLE, 1.0f, 1.1f); snd(SN_PORTAL, 1.0f, 0.6f); break;
        case A_FBOOK: use_up_hand(); fbs.req = 1; break; /* arena kurulumu agdan bagimsiz, guncelleme dongusunde yapilir */
        case A_BENCH: open_craft(1); break;
        case A_FURN: open_craft(2); break;
        case A_BED: use_bed(r.x, r.y, r.z); break;
        case A_CHEST: if (!sd_try_start(r.x, r.y, r.z)) open_chest(r.x, r.y, r.z); break; /* iskelet sandigi: Kum Dinozoru */
        case A_DOOR: if (!yt_knock(r.x, r.y, r.z)) toggle_door(r.x, r.y, r.z); break;
        case A_GIFT: if (yt_gift(hid)) use_up_hand(); break;
        case A_YDOOR: yd_use(); break;
        case A_WAKE: yt_use_wake(); break;
        default: break;
        }
        return;
    }
    if ((pr & PSP_CTRL_LTRIGGER) && mi >= 0 && mobs[mi].type == MOB_SHEEP) say("KIRPMAK ICIN MAKAS GEREKLI");
    if (mi < 0 && use_item(&r, B, pr)) { eatT = 0; return; }
    if (hid == FSTEEL && (pr & PSP_CTRL_LTRIGGER) && r.hit) { /* cakmak: TNT yak / ates cikar */
        if (tb == TNT) { snd(SN_IGNITE, 0.8f, 1.0f); prime_tnt(r.x, r.y, r.z, 3.5f); wear(1); }
        else if (gb(r.px, r.py, r.pz) == AIR) { snd(SN_IGNITE, 0.8f, 1.0f); add_fire(r.px, r.py, r.pz); wear(1); }
    }
    if ((hid == PORK || hid == COOKED || hid == APPLE || hid == BREAD || hid == CARROTI) && mode == 1 && food < 20 && (B & PSP_CTRL_LTRIGGER) && !useLock) {
        eatT += dt; eatSndT -= dt;
        if (eatSndT <= 0) { eatSndT = 0.35f; snd(SN_EAT, 0.7f, 0.85f + rndf() * 0.3f); }
        if (eatT >= 1.6f) {
            eatT = 0;
            snd(SN_BURP, 0.6f, 1.0f);
            float fv = hid == COOKED ? 8 : (hid == BREAD ? 6 : (hid == APPLE ? 4 : 3));
            float sv = hid == COOKED ? 12.8f : (hid == BREAD ? 7.2f : (hid == APPLE ? 2.4f : (hid == CARROTI ? 3.6f : 1.8f)));
            food = fminf(20, food + fv); sat = fminf(food, sat + sv);
            if (--inv[hot].n == 0) inv[hot].id = 0;
        }
    } else { eatT = 0; eatSndT = 0; }
    if ((B & PSP_CTRL_LTRIGGER) && !useLock && placecd <= 0 && mi < 0 && r.hit && is_block(inv[hot].id) && inv[hot].n > 0) {
        placecd = 0.22f;
        place_block(&r);
    }
}

#define MOB_LIMIT 8      /* ayni anda en cok canli; biri olmeden yenisi dogmaz */
#define UNDER_DEPTH 4    /* oyuncu yuzeyin bu kadar altindaysa... */
#define UNDER_UP 4.0f    /* ...bu kadar (ve daha) yukarisinda canli dogmaz */
#define MOB_NEAR 4.0f    /* bu kadar yakindaki canli arkada olsa da islenir */
/* oyuncunun yuzeyden derinligi (agac yaprak / govdesi tavan sayilmaz) */
static int player_depth(void) {
    int x = (int)floorf(pl.x), z = (int)floorf(pl.z);
    if (x < 0 || z < 0 || x >= WX || z >= WZ) return 0;
    int y = topy[x + WX * z];
    while (y > 0 && (world[IDX(x, y, z)] == LEAVES || world[IDX(x, y, z)] == LOG || !blocks_light(world[IDX(x, y, z)]))) y--;
    return y + 1 - (int)floorf(pl.y + 0.1f);
}
static void spawn_mob(int type, float x, float y, float z) {
    int alive = 0;
    for (int i = 0; i < MAXMOB; i++) alive += mobs[i].alive;
    if (alive >= MOB_LIMIT) return;
    if (y - pl.y >= UNDER_UP && player_depth() >= UNDER_DEPTH) return;
    for (int i = 0; i < MAXMOB; i++) if (!mobs[i].alive) {
        memset(&mobs[i], 0, sizeof(Mob));
        mobs[i].alive = 1; mobs[i].type = type; mobs[i].hp = mob_hostile(type) ? 20 : 10;
        mobs[i].e.x = x; mobs[i].e.y = y; mobs[i].e.z = z;
        mobs[i].yaw = rndf() * 2 * PI; mobs[i].voice = 2 + rndf() * 10;
        return;
    }
}
/* ---- canavar kafesi: oyuncu yaklasinca etrafinda zombi uretir ---- */
static float sp_cd[16]; static int sp_key[16];
static void update_spawners(float dt) {
    static float scanT;
    for (int i = 0; i < 16; i++) if (sp_cd[i] > 0) sp_cd[i] -= dt;
    scanT -= dt;
    if (scanT > 0) return;
    scanT = 0.5f;
    if (cur_dim != 0 || mode == 0 || (void_done && !reborn)) return;
    int px = (int)floorf(pl.x), py = (int)floorf(pl.y), pz = (int)floorf(pl.z);
    for (int y = py - 6; y <= py + 6; y++)
        for (int z = pz - 12; z <= pz + 12; z++)
            for (int x = px - 12; x <= px + 12; x++) {
                if (!inb(x, y, z) || world[IDX(x, y, z)] != SPAWNER) continue;
                float dx = x + .5f - pl.x, dy = y + .5f - pl.y, dz = z + .5f - pl.z;
                if (dx * dx + dy * dy + dz * dz > 13.0f * 13.0f) continue;
                int key = x + WX * (z + WZ * y), s = -1;
                for (int i = 0; i < 16; i++) if (sp_key[i] == key) { s = i; break; }
                if (s < 0) for (int i = 0; i < 16; i++) if (sp_cd[i] <= 0) { s = i; sp_key[i] = key; sp_cd[i] = 1.5f; break; }
                if (s < 0 || sp_cd[s] > 0) continue;
                sp_cd[s] = 3.5f + rndf() * 3.0f;
                int near = 0;
                for (int i = 0; i < MAXMOB; i++) {
                    if (!mobs[i].alive || !mob_hostile(mobs[i].type)) continue;
                    float ex = mobs[i].e.x - (x + .5f), ey = mobs[i].e.y - y, ez = mobs[i].e.z - (z + .5f);
                    if (ex * ex + ey * ey + ez * ez < 10.0f * 10.0f) near++;
                }
                if (near >= 4) continue;
                for (int tr = 0; tr < 12; tr++) {
                    int sx = x + (int)(rnd() % 7) - 3, sz = z + (int)(rnd() % 7) - 3, sy = y + (int)(rnd() % 3) - 1;
                    if (gb(sx, sy, sz) != AIR || gb(sx, sy + 1, sz) != AIR || !solid_b(gb(sx, sy - 1, sz))) continue;
                    spawn_mob(rndf() < 0.25f ? MOB_SHEERHA : MOB_ZOMBIE, sx + .5f, (float)sy, sz + .5f);
                    spawn_particles(x, y, z, SPAWNER);
                    snd_at(SN_STONE, x + .5f, y + .5f, z + .5f, 0.6f, 0.6f);
                    break;
                }
            }
}
static void try_spawn(void) {
    int passive = 0, cnt = 0, goats = 0;
    for (int i = 0; i < MAXMOB; i++) if (mobs[i].alive) { cnt++; if (!mob_hostile(mobs[i].type)) passive++; if (mobs[i].type == MOB_GOAT) goats++; }
    if (cnt >= MAXMOB) return;
    float a = rndf() * 2 * PI, d = 14 + rndf() * 22;
    int x = (int)(pl.x + cosf(a) * d), z = (int)(pl.z + sinf(a) * d);
    if (x < 2 || z < 2 || x >= WX - 2 || z >= WZ - 2) return;
    int y = topy[x + WX * z];
    if (y < 0 || (gb(x, y + 1, z) != AIR && !is_plant(gb(x, y + 1, z))) || gb(x, y + 2, z) != AIR) return;
    if (night() && cnt - passive < 8 && rndf() < 0.7f) spawn_mob(rndf() < 0.3f ? MOB_SHEERHA : MOB_ZOMBIE, x + .5f, y + 1, z + .5f);
    else if (mtn) { /* dag bolgesi: kayalik / karli yamaclarda keciler */
        u8 b = gb(x, y, z);
        if (goats < 14 && y >= 34 && (b == GRASS || b == STONE || b == SNOW || b == GRAVEL)) spawn_mob(MOB_GOAT, x + .5f, y + 1, z + .5f);
    }
    else if (goats < 6 && z < RIM_W + 8 && y >= 38 && (gb(x, y, z) == STONE || gb(x, y, z) == GRASS || gb(x, y, z) == SNOW || gb(x, y, z) == GRAVEL)) spawn_mob(MOB_GOAT, x + .5f, y + 1, z + .5f); /* yeryuzunun kuzey dagindaki keciler */
    else if (passive < 10 && !night() && gb(x, y, z) == GRASS) spawn_mob(rndf() < 0.55f ? MOB_SHEEP : MOB_PIG, x + .5f, y + 1, z + .5f);
}
/* ---- yaratik yapay zekasi yardimcilari ---- */
static float wrapa_m(float a) { while (a > PI) a -= 2 * PI; while (a < -PI) a += 2 * PI; return a; }
static int mob_sees(const Mob *m) { /* arada duvar var mi */
    float ax = m->e.x, ay = m->e.y + mob_h(m->type) * 0.85f, az = m->e.z;
    float dx = pl.x - ax, dy = pl.y + eyeH - ay, dz = pl.z - az;
    int n = (int)(sqrtf(dx * dx + dy * dy + dz * dz) * 2.0f) + 1;
    for (int k = 1; k < n; k++) {
        float t = (float)k / n;
        if (opaque_b(gb((int)floorf(ax + dx * t), (int)floorf(ay + dy * t), (int)floorf(az + dz * t)))) return 0;
    }
    return 1;
}
/* (wx,wz) yonunde yurunebilir mi: yuksek duvar, ucurum, (dolasirken) su yok */
static int mob_path_ok(const Mob *m, float wx, float wz, int chasing) {
    int x = (int)floorf(m->e.x + wx * 0.9f), z = (int)floorf(m->e.z + wz * 0.9f), y = (int)floorf(m->e.y + 0.1f);
    int tall = mob_h(m->type) > 1.0f;
    if (solid_b(gb(x, y, z))) return !solid_b(gb(x, y + 1, z)) && !(tall && solid_b(gb(x, y + 2, z))); /* tek blok: ziplar */
    if (tall && solid_b(gb(x, y + 1, z))) return 0;
    for (int k = 0; k <= (chasing ? 4 : 2); k++) {
        u8 b = gb(x, y - k, z);
        if (b == FIRE || b == CACTUS || b == MAGMA || b == LAVA) return 0;
        if (is_water(b)) return chasing || is_water(gb(x, y, z));
        if (solid_b(b)) return 1;
    }
    return 0;
}
/* engel varsa yanindan dolanacak yon secer */
static void mob_steer(const Mob *m, int i, float *wx, float *wz, int chasing) {
    static const float A[7] = {0, 0.7f, -0.7f, 1.4f, -1.4f, 2.2f, -2.2f};
    if (!*wx && !*wz) return;
    float side = (i & 1) ? 1.0f : -1.0f;
    for (int k = 0; k < 7; k++) {
        float c = cosf(A[k] * side), s = sinf(A[k] * side);
        float x = *wx * c - *wz * s, z = *wx * s + *wz * c;
        if (mob_path_ok(m, x, z, chasing)) { *wx = x; *wz = z; return; }
    }
    *wx = *wz = 0;
}
static int in_view(float x, float y, float z, float R);
static void update_mobs(float dt) {
    update_spawners(dt);
    spawnT -= dt;
    if (spawnT <= 0) { spawnT = 3; if (!cur_dim && !(void_done && !reborn)) try_spawn(); } /* yikik yeryuzunde canavar cikmaz */
    for (int i = 0; i < MAXMOB; i++) {
        Mob *m = &mobs[i];
        if (!m->alive) continue;
        float dx = pl.x - m->e.x, dz = pl.z - m->e.z, d = sqrtf(dx * dx + dz * dz) + 0.001f;
        if (d > 80) { m->alive = 0; continue; }
        if (d > 48) continue; /* uzaktaki yaratiklar islenmez */
        if (d > MOB_NEAR && !in_view(m->e.x, m->e.y + 1, m->e.z, 2.0f)) continue; /* bakilmayan yondekiler donuk */
        if (m->hurt > 0) m->hurt -= dt;
        if (m->panic > 0) m->panic -= dt;
        if (m->shorn > 0) m->shorn -= dt;
        if (m->slow > 0) { /* kemik kilici: yavas, beyaz kiragi tanecikleri */
            m->slow -= dt;
            if (rnd() % 14 == 0) spawn_particles((int)floorf(m->e.x), (int)floorf(m->e.y + 0.8f), (int)floorf(m->e.z), SNOW);
        }
        m->voice -= dt;
        if (m->voice <= 0) {
            m->voice = 6 + rndf() * 12;
            if (m->type != MOB_SHEERHA) snd_at(mob_voice(m->type), m->e.x, m->e.y + 0.8f, m->e.z, 0.6f, 0.9f + rndf() * 0.25f);
        }
        /* yaratici modda hicbir yaratik oyuncuyu hedef almaz */
        int angry = mode == 1 && mob_hostile(m->type);
        float wx = 0, wz = 0, sp = 1.1f;
        if (m->stun > 0) m->stun -= dt;
        int chasing = 0, sees = 0;
        if (angry) { /* gorme / duyma ve hafiza */
            float hear = sneak ? 2.5f : (sprint ? 10.0f : 6.0f);
            m->losT -= dt;
            if (m->losT <= 0) { m->losT = 0.18f + (i % 5) * 0.012f; m->los = d < 24 && mob_sees(m); } /* her karede isin atma */
            sees = m->los;
            if (sees || d < hear) { m->memory = 6.0f; m->lx = pl.x; m->lz = pl.z; }
            else if (m->memory > 0) m->memory -= dt;
            chasing = m->memory > 0;
        } else m->memory = 0;
        if (chasing) {
            float tx = m->lx - m->e.x, tz = m->lz - m->e.z, td = sqrtf(tx * tx + tz * tz);
            if (td > 0.6f) { wx = tx / td; wz = tz / td; }
            else if (!sees) m->memory = fminf(m->memory, 1.5f);
        } else { /* barisci dolasma; vurulan hayvan kacar */
            m->timer -= dt;
            if (m->timer <= 0) {
                m->timer = 2 + rndf() * 4;
                if (rndf() < 0.6f) { float a = rndf() * 2 * PI; m->dx = cosf(a); m->dz = sinf(a); } else m->dx = m->dz = 0;
            }
            wx = m->dx; wz = m->dz;
            if (m->panic > 0 && !mob_hostile(m->type)) { wx = -dx / d; wz = -dz / d; sp = 2.8f; }
            else if (m->type == MOB_VILLAGER) { /* evinin cevresinde dolasir, yaklasana bakar */
                float ox = m->hx - m->e.x, oz = m->hz - m->e.z, od = sqrtf(ox * ox + oz * oz);
                if (od > 6.0f) { wx = ox / od; wz = oz / od; }
                if (d < 2.5f) { wx = wz = 0; m->yaw = atan2f(-dx, -dz); }
            }
        }
        if (m->type == MOB_SHEERHA) { /* patlayici bocek: gormeden patlamaz, kacinca fitil yavasca soner */
            if (chasing) sp = 2.3f;
            if (angry && d < 3.0f && fabsf(pl.y - m->e.y) < 2.0f && sees) {
                float before = m->atk;
                m->atk += dt; wx = wz = 0;
                if (before == 0) snd_at(SN_FUSE, m->e.x, m->e.y + 0.5f, m->e.z, 0.9f, 0.7f);
                if (before == 0 || (int)(m->atk * m->atk * 5) != (int)(before * before * 5))
                    snd_at(SN_BEEP, m->e.x, m->e.y + 0.5f, m->e.z, 0.9f, 0.9f + m->atk * 0.3f);
                if (m->atk >= 1.5f) {
                    m->alive = 0;
                    explode((int)floorf(m->e.x), (int)floorf(m->e.y + 0.5f), (int)floorf(m->e.z), 3, 0);
                    continue;
                }
            } else m->atk = fmaxf(0, m->atk - dt * 1.5f);
        } else if (angry) { /* zombi: once kolunu kaldirir (kacma firsati), sonra vurur */
            if (chasing) sp = 2.6f;
            int reach = d < 1.5f && fabsf(pl.y - m->e.y) < 1.6f && sees;
            if (m->atk > 0) m->atk -= dt;
            if (m->stun > 0) m->windup = 0;
            else if (m->windup > 0) {
                m->windup += dt; sp = 0.8f;
                if (m->windup >= 0.45f) {
                    m->windup = 0; m->atk = 0.9f;
                    if (reach) { hurt(3); pl.vx += dx / d * 6; pl.vz += dz / d * 6; pl.vy = 4; }
                }
            } else if (reach && m->atk <= 0) m->windup = 0.001f;
            if (d < 0.9f) wx = wz = 0; /* oyuncunun icine girmez */
        }
        if (m->type == MOB_ZOMBIE && dayf > 0.6f && lit((int)m->e.x, (int)m->e.y + 1, (int)m->e.z)) { m->hp -= dt * 2; m->hurt = 0.1f; if (m->hp <= 0) m->alive = 0; }
        if (m->e.ground) mob_steer(m, i, &wx, &wz, chasing);
        float fwx = wx, fwz = wz;
        if (m->windup > 0) { fwx = dx / d; fwz = dz / d; }
        if (fwx || fwz) m->yaw += clampf(wrapa_m(atan2f(-fwx, -fwz) - m->yaw), -9.0f * dt, 9.0f * dt); /* yumusak donus */
        for (int j = 0; j < MAXMOB; j++) { /* ust uste binmesinler */
            if (j == i || !mobs[j].alive) continue;
            float ox = m->e.x - mobs[j].e.x, oz = m->e.z - mobs[j].e.z, o = ox * ox + oz * oz;
            if (o < 0.64f && o > 0.0001f) { o = sqrtf(o); wx += ox / o * (0.8f - o); wz += oz / o * (0.8f - o); }
        }
        float kk = clampf((m->e.ground && on_ice(&m->e) ? 1.0f : (m->stun > 0 ? 1.5f : 8.0f)) * dt, 0, 1); /* sersemken geri tepme korunur */
        if (m->stun > 0) wx = wz = 0;
        if (m->slow > 0) sp *= 0.35f;
        m->e.vx += (wx * sp - m->e.vx) * kk;
        m->e.vz += (wz * sp - m->e.vz) * kk;
        int inw = in_water(m->e.x, m->e.y + 0.2f, m->e.z);
        if (in_lava(m->e.x, m->e.y + 0.3f, m->e.z)) { inw = 1; m->hp -= dt * 6; m->hurt = 0.1f; if (m->hp <= 0) { m->alive = 0; continue; } } /* lavda yanar */
        float flx, flz;
        water_flow(m->e.x, m->e.y + 0.1f, m->e.z, &flx, &flz);
        m->e.vx += flx * 1.7f * kk; m->e.vz += flz * 1.7f * kk;
        m->e.vy -= (inw ? 4 : 26) * dt;
        if (inw) m->e.vy = fmaxf(m->e.vy, -1.5f) + 12 * dt;
        int bl = phys_move(&m->e, mob_hw(m->type), mob_h(m->type), dt);
        unstick(&m->e, mob_hw(m->type), mob_h(m->type));
        m->anim += sqrtf(m->e.vx * m->e.vx + m->e.vz * m->e.vz) * dt * 5.0f;
        if (m->type == MOB_SHEERHA) { /* SHEERHA yururken agir tank adimi + zincir sesi */
            float spd = sqrtf(m->e.vx * m->e.vx + m->e.vz * m->e.vz);
            if (spd > 0.4f && m->e.ground) {
                m->stepT -= dt;
                if (m->stepT <= 0) {
                    m->stepT = clampf(0.68f * 1.1f / spd, 0.45f, 0.8f); /* hizlandikca biraz siklasir ama hep agir kalir */
                    snd_at(SN_TANK, m->e.x, m->e.y + 0.3f, m->e.z, 1.0f, 0.92f + rndf() * 0.14f);
                }
            } else m->stepT = 0.1f;
        }
        if (bl && m->e.ground && (wx || wz)) m->e.vy = 7.5f;
        if (m->e.y < -10) m->alive = 0;
    }
}
/* ================= KARA SHEERHA: karanlik dunya boss'u ================= */
static float wrapa(float a) { while (a > PI) a -= 2 * PI; while (a < -PI) a += 2 * PI; return a; }
static float boss_dist(void) { float dx = pl.x - boss.x, dz = pl.z - boss.z; return sqrtf(dx * dx + dz * dz) + 0.001f; }
static void boss_turn(float tx, float tz, float rate, float dt) {
    float want = atan2f(-(tx - boss.x), -(tz - boss.z));
    float d = wrapa(want - boss.yaw), s = rate * dt;
    boss.yaw += clampf(d, -s, s);
}
static void boss_ground(float dt) { /* arenada duz; disarida en cok bir blok yukselir */
    float ax = boss.x - (boss.cx + .5f), az = boss.z - (boss.cz + .5f), fl;
    if (ax * ax + az * az < (ARENA_R + 3.0f) * (ARENA_R + 3.0f)) fl = (float)boss.cy;
    else {
        int xi = (int)floorf(boss.x), zi = (int)floorf(boss.z);
        fl = boss.y;
        if (xi >= 0 && zi >= 0 && xi < WX && zi < WZ && topy[xi + WX * zi] >= 0) fl = topy[xi + WX * zi] + 1.0f;
        if (fl > boss.y + 1.2f) fl = boss.y; /* yoldaki yuksek engeller ezilir */
    }
    boss.y += (fl - boss.y) * clampf(12 * dt, 0, 1);
}
static void boss_step_snd(float spd, float dt) {
    if (spd > 0.5f) {
        boss.stepT -= dt;
        if (boss.stepT <= 0) {
            boss.stepT = clampf(1.5f / spd, 0.22f, 0.9f);
            snd_at(SN_TANK, boss.x, boss.y + .3f, boss.z, 1.0f, 0.5f + rndf() * 0.08f);
            boss.shk = fmaxf(boss.shk, 0.08f);
        }
    } else boss.stepT = 0.1f;
    boss.wheel += spd * dt * 0.8f;
}
static void boss_move(float vx, float vz, float dt) {
    boss.x = clampf(boss.x + vx * dt, 3, WX - 3); boss.z = clampf(boss.z + vz * dt, 3, WZ - 3);
}
static void boss_smash(int maxn) { /* govdenin kapladigi bloklari ezer */
    int n = 0;
    int x0 = (int)floorf(boss.x - BOSS_R), x1 = (int)floorf(boss.x + BOSS_R);
    int z0 = (int)floorf(boss.z - BOSS_R), z1 = (int)floorf(boss.z + BOSS_R);
    int y0 = (int)floorf(boss.y + 0.1f), y1 = (int)floorf(boss.y + 2.9f);
    for (int y = y0; y <= y1 && n < maxn; y++)
        for (int z = z0; z <= z1 && n < maxn; z++)
            for (int x = x0; x <= x1 && n < maxn; x++) {
                float dx = x + .5f - boss.x, dz = z + .5f - boss.z;
                if (dx * dx + dz * dz > (BOSS_R + 0.5f) * (BOSS_R + 0.5f)) continue;
                u8 b = gb(x, y, z);
                if (b == AIR || unbreakable(b) || is_water(b) || b == FIRE) continue;
                if (n == 0) snd_at(mat_snd(b), x + .5f, y + .5f, z + .5f, 1.0f, 0.6f);
                spawn_particles(x, y, z, b);
                sb(x, y, z, AIR); n++;
            }
}
static void boss_push(void) { /* oyuncu bossun icine giremez */
    float dx = pl.x - boss.x, dz = pl.z - boss.z, d = sqrtf(dx * dx + dz * dz) + 0.001f;
    float lim = BOSS_R + 0.35f, h = 1.3f + 1.6f * boss.rise;
    if (d < lim && pl.y < boss.y + h && pl.y + 1.8f > boss.y) {
        pl.x = boss.x + dx / d * lim; pl.z = boss.z + dz / d * lim;
        float vn = pl.vx * dx / d + pl.vz * dz / d;
        if (vn < 0) { pl.vx -= vn * dx / d; pl.vz -= vn * dz / d; }
    }
}
/* nisan isini bossu (govde + kafa) buluyor mu */
static int boss_ray(float reach, float *dist) {
    if (cur_dim != 1 || !boss.on || boss.dead || boss.state == BS_DEAD) return 0;
    float dx, dy, dz; look_dir(&dx, &dy, &dz);
    float ex = pl.x, ey = pl.y + eyeH, ez = pl.z;
    float fx = -sinf(boss.yaw), fz = -cosf(boss.yaw), hzw = lerp(0.2f, 2.25f, boss.rise), bh = 1.3f + 1.6f * boss.rise;
    for (float t = 0.3f; t < reach; t += 0.15f) {
        float x = ex + dx * t, y = ey + dy * t, z = ez + dz * t;
        float bx = x - boss.x, bz = z - boss.z;
        if (bx * bx + bz * bz < (BOSS_R + 0.1f) * (BOSS_R + 0.1f) && y > boss.y && y < boss.y + bh) { *dist = t; return 1; }
        if (boss.rise > 0.1f) {
            float hx = x - (boss.x + fx * hzw), hz = z - (boss.z + fz * hzw);
            if (hx * hx + hz * hz < 1.0f && y > boss.y + 0.5f && y < boss.y + 2.4f) { *dist = t; return 1; }
        }
    }
    return 0;
}
static void boss_wake(void) {
    boss.state = BS_WAKE; boss.t = 0; boss.shk = 0.7f;
    snd(SN_RUMBLE, 1.0f, 0.8f);
    say("BIR SEY UYANIYOR...");
}
static void boss_blink(void) { /* isik hizinda oyuncunun onunde belirir */
    float fx = -sinf(yaw), fz = -cosf(yaw);
    boss.sx = boss.x; boss.sz = boss.z;
    boss.tx = pl.x + fx * 5.2f; boss.tz = pl.z + fz * 5.2f;
    boss.state = BS_BLINK; boss.t = 0; boss.heard = 0; boss.moved = 0;
    snd(SN_FUSE, 1.0f, 0.45f);
}
static void boss_start_roar(void) {
    boss.state = BS_ROAR; boss.t = 0; boss.atk = BA_NONE; boss.beamOn = 0;
    snd(SN_ROAR, 1.0f, 0.8f); boss.shk = 1.0f;
    boss_pillars_sb(1); /* arena sutunlari yanar */
    say("BOSS SAVASI!");
}
static void boss_cancel_fight(void) {
    boss.state = BS_LEAVE; boss.sleepy = 1; boss.atk = BA_NONE; boss.beamOn = 0; boss.hp = BOSS_HP;
    boss.phase2 = 0; boss.cool = 8; boss.vuln = 0;
    boss_pillars_sb(0);
    say("KARA SHEERHA GERI CEKILDI");
}
static void boss_die(void) {
    boss.state = BS_DEAD; boss.t = 0; boss.atk = BA_NONE; boss.beamOn = 0; boss.rear = 0;
    snd(SN_ROAR, 1.0f, 0.55f); snd(SN_RUMBLE, 1.0f, 0.7f); boss.shk = 1.0f;
    say("KARA SHEERHA YENILDI!");
}
static void boss_open_portal(void) { /* arena ortasinda eve donus portali: gercek cerceve bloklari */
    int cx = boss.cx, cz = boss.cz, y0 = boss.cy;
    sb(cx, y0 - 1, cz, BEDROCK); /* yenildi isareti */
    for (int x = -2; x <= 2; x++)
        for (int y = 0; y <= 4; y++) sb(cx + x, y0 + y, cz, (x == -2 || x == 2 || y == 4) ? FRAME : AIR);
}
/* oyuncunun sesi: uyurken ve uyanik beklerken bossu ceker */
static void boss_noise(float amt) {
    if (cur_dim != 1 || !boss.on || boss.dead) return;
    float d = boss_dist();
    if (boss.state == BS_SLEEP) {
        if (d < ALERT_R) boss.alert += amt * (1.0f - d / ALERT_R) * 1.4f;
    } else if (boss.state == BS_HUNT) {
        if (boss.cool <= 0 && amt >= 0.3f && d < ALERT_R + 8) { boss.heard += amt * (1.0f - 0.6f * d / (ALERT_R + 8)); boss.quiet = 0; }
    } else if (boss.state == BS_STARE) {
        if (amt >= 0.3f) boss.moved = 1;
    }
}
static void boss_blast(int cx, int cy, int cz) {
    if (cur_dim != 1 || !boss.on || boss.dead) return;
    float dx = boss.x - cx - .5f, dy = boss.y + 1.4f - cy - .5f, dz = boss.z - cz - .5f;
    if (dx * dx + dy * dy + dz * dz < 64.0f) boss_hit(20.0f);
}
static void boss_hit(float dmg) {
    if (!boss.on || boss.dead || cur_dim != 1) return;
    switch (boss.state) {
    case BS_SLEEP: boss.alert = 2.0f; return;                  /* vurulan kubbe uyanir */
    case BS_HUNT: case BS_STARE: boss_start_roar(); return;   /* hareket: savas baslar */
    case BS_FIGHT: break;
    default: return;
    }
    if (boss.vuln) dmg *= 1.5f;
    boss.hp -= dmg; boss.hurt = 0.18f;
    snd_at(SN_HIT, boss.x, boss.y + 1.2f, boss.z, 1.0f, 0.55f);
    if (boss.hp <= 0) { boss.hp = 0; boss_die(); return; }
    if (!boss.phase2 && boss.hp <= BOSS_HP * 0.5f) { /* ikinci evre: hizlanir */
        boss.phase2 = 1; boss.atk = BA_REST; boss.at = 0; boss.restLen = 1.6f; boss.beamOn = 0; boss.vuln = 0;
        snd(SN_ROAR, 1.0f, 1.15f); boss.shk = 1.0f;
        say("KARA SHEERHA OFKELENDI!");
    }
}
static float boss_rev_t(void) { return boss.phase2 ? 0.95f : 1.3f; }
static float boss_lock_t(void) { return boss_rev_t() - 0.55f; }
static void boss_pick_attack(float d) {
    int a = (d > 12.0f || (boss.last != BA_LASER && rndf() < 0.45f)) ? BA_LASER : BA_REV;
    if (boss.last == a && rndf() < 0.6f) a = (a == BA_LASER) ? BA_REV : BA_LASER;
    boss.last = a; boss.atk = a; boss.at = 0; boss.sub = 0; boss.hitDone = 0; boss.openM = 0; boss.beamOn = 0;
    boss.combo = boss.phase2 ? 1 : 0;
    boss.ltx = pl.x; boss.lty = pl.y + 1.0f; boss.ltz = pl.z; /* lazer hedefi oyuncunun bulundugu noktadan baslar */
    snd_at(SN_CHARGE, boss.x, boss.y + 1.2f, boss.z, 1.0f, a == BA_LASER ? 1.0f : 0.6f);
}
#define BEAM_FWD 3.05f
#define BEAM_Y 1.25f
static void boss_laser(float dt) {
    float aimT = boss.phase2 ? 0.9f : 1.15f, fireT = boss.phase2 ? 2.0f : 1.5f;
    boss.at += dt;
    /* Lazer oyuncuyu ANINDA degil, GECIKMELI takip eder: hedef nokta oyuncunun az onceki konumuna dogru
     * yavasca kayar. Sarj sirasinda hizli, ates ederken yavas -> oyuncu yana kosarak kacabilir. */
    float lag = boss.sub == 0 ? 6.0f : (boss.phase2 ? 1.5f : 1.1f); /* buyuk = hizli takip, kucuk = daha cok gecikme */
    float lk = clampf(lag * dt, 0, 1);
    boss.ltx += (pl.x - boss.ltx) * lk; boss.lty += (pl.y + 1.0f - boss.lty) * lk; boss.ltz += (pl.z - boss.ltz) * lk;
    boss_turn(boss.ltx, boss.ltz, boss.sub == 0 ? 4.0f : (boss.phase2 ? 1.1f : 0.75f), dt);
    if (boss.sub == 0) {
        boss.openM = clampf(boss.at / aimT, 0, 1);
        if (boss.at >= aimT) { boss.sub = 1; boss.at = 0; boss.lsnd = 0; }
        return;
    }
    boss.openM = 1;
    float fx = -sinf(boss.yaw), fz = -cosf(boss.yaw);
    float mx = boss.x + fx * BEAM_FWD, my = boss.y + BEAM_Y, mz = boss.z + fz * BEAM_FWD;
    float tx = boss.ltx - mx, ty = boss.lty - my, tz = boss.ltz - mz, hd = sqrtf(tx * tx + tz * tz) + 0.01f;
    float wp = clampf(atan2f(ty, hd), -0.7f, 0.4f);
    boss.aimP += clampf(wp - boss.aimP, -0.7f * dt, 0.7f * dt);
    float cp = cosf(boss.aimP), sp = sinf(boss.aimP), dx = fx * cp, dy = sp, dz = fz * cp, L = 0;
    int hit = 0, hx = 0, hy = 0, hz = 0;
    for (; L < 46.0f; L += 0.5f) { /* isin ilk dolu bloga kadar gider: blok arkasina sigin */
        float px = mx + dx * L, py = my + dy * L, pz = mz + dz * L;
        int bx = (int)floorf(px), by = (int)floorf(py), bz = (int)floorf(pz);
        if (py < 0) break;
        if (solid_b(gb(bx, by, bz))) { hit = 1; hx = bx; hy = by; hz = bz; break; }
    }
    boss.beamLen = L; boss.beamHit = hit; boss.beamOn = 1;
    float qx = pl.x - mx, qy = pl.y + 0.9f - my, qz = pl.z - mz;
    float t = clampf(qx * dx + qy * dy + qz * dz, 0, L);
    qx -= dx * t; qy -= dy * t; qz -= dz * t;
    if (qx * qx + qy * qy + qz * qz < 0.72f) hurt(boss.phase2 ? 4.0f : 3.0f);
    if (hit && boss.burnT <= 0) { /* isin vurdugu blogu eritir (arena zemini haric) */
        u8 b = gb(hx, hy, hz);
        if (!unbreakable(b) && hy >= boss.cy) { spawn_particles(hx, hy, hz, b); sb(hx, hy, hz, AIR); }
        boss.burnT = 0.35f;
    }
    boss.lsnd -= dt;
    if (boss.lsnd <= 0) { boss.lsnd = 0.8f; snd_at(SN_LASER, mx, my, mz, 1.0f, 1.0f); }
    boss.shk = fmaxf(boss.shk, 0.12f);
    if (boss.at >= fireT) { boss.beamOn = 0; boss.openM = 0; boss.atk = BA_REST; boss.at = 0; boss.restLen = 1.0f; boss.vuln = 0; }
}
static void boss_rev(float dt) { /* hucum oncesi: geri cekilir, tekerler doner, yol yere isaretlenir */
    float revT = boss_rev_t(), lockAt = boss_lock_t();
    boss.at += dt; boss.wheel += dt * 25; boss.shk = fmaxf(boss.shk, 0.15f);
    if (boss.at < lockAt) {
        float dx = pl.x - boss.x, dz = pl.z - boss.z, d = sqrtf(dx * dx + dz * dz) + 0.001f;
        boss_turn(pl.x, pl.z, 5.0f, dt);
        boss_move(-dx / d * 1.2f, -dz / d * 1.2f, dt);
        boss.dirx = dx / d; boss.dirz = dz / d; boss.rushTot = clampf(d + 16.0f, 20.0f, 44.0f);
    } else boss_turn(boss.x + boss.dirx * 10, boss.z + boss.dirz * 10, 9.0f, dt);
    if ((int)(boss.at / 0.25f) != (int)((boss.at - dt) / 0.25f)) snd_at(SN_TANK, boss.x, boss.y + .3f, boss.z, 1.0f, 0.45f);
    if (boss.at >= revT) {
        boss.atk = BA_RUSH; boss.at = 0; boss.rushLeft = boss.rushTot; boss.hitDone = 0;
        boss.yaw = atan2f(-boss.dirx, -boss.dirz);
        snd(SN_ROAR, 0.7f, 1.3f);
    }
}
static void boss_rush(float dt) { /* sarjli hucum: yoldaki her seyi ezer, oyuncunun uzerinden gecer */
    float spd = boss.phase2 ? 22.0f : 18.0f, step = spd * dt;
    if (step > boss.rushLeft) step = boss.rushLeft;
    float ox = boss.x, oz = boss.z;
    boss.x = clampf(boss.x + boss.dirx * step, 3, WX - 3); boss.z = clampf(boss.z + boss.dirz * step, 3, WZ - 3);
    boss.rushLeft -= step;
    if (fabsf(boss.x - ox) + fabsf(boss.z - oz) < step * 0.5f) boss.rushLeft = 0; /* dunya kenarina carpti */
    boss.wheel += dt * 40; boss.shk = fmaxf(boss.shk, 0.4f);
    boss_step_snd(spd, dt);
    float dx = pl.x - boss.x, dz = pl.z - boss.z, d = sqrtf(dx * dx + dz * dz);
    if (!boss.hitDone && d < BOSS_R + 0.6f && fabsf(pl.y - boss.y) < 3.0f) {
        boss.hitDone = 1; hurt(boss.phase2 ? 10.0f : 8.0f);
        float sx = -boss.dirz, sz = boss.dirx, side = (dx * sx + dz * sz) >= 0 ? 1.0f : -1.0f;
        pl.vx = boss.dirx * 10 + sx * side * 8; pl.vz = boss.dirz * 10 + sz * side * 8; pl.vy = 9.0f; pl.ground = 0;
        snd(SN_HIT, 1.0f, 0.5f);
    }
    boss_smash(40);
    if (boss.rushLeft <= 0.01f) {
        if (boss.phase2 && boss.combo > 0) { boss.combo = 0; boss.atk = BA_REV; boss.at = 0; boss.hitDone = 0; }
        else {
            boss.atk = BA_REST; boss.at = 0; boss.restLen = boss.phase2 ? 1.4f : 2.0f; boss.vuln = 1; /* yorgun: daha cok hasar */
            snd_at(SN_GROAN, boss.x, boss.y + 1.0f, boss.z, 1.0f, 0.4f);
        }
    }
}
static void boss_update(float dt) {
    if (cur_dim != 1 || !boss.on) { boss.light = fmaxf(0, boss.light - dt); boss.shake = 0; return; }
    if (boss.hurt > 0) boss.hurt -= dt;
    if (boss.burnT > 0) boss.burnT -= dt;
    if (boss.bump > 0) boss.bump -= dt;
    if (boss.cool > 0) boss.cool -= dt;
    boss.shk = fmaxf(0, boss.shk - dt * 1.3f);
    float dc = sqrtf((pl.x - boss.cx - .5f) * (pl.x - boss.cx - .5f) + (pl.z - boss.cz - .5f) * (pl.z - boss.cz - .5f));
    float want = (boss.state >= BS_ROAR || boss.dead) && dc < ARENA_R + 14 ? 1.0f : 0.0f;
    boss.light += clampf(want - boss.light, -dt * 0.5f, dt * 0.45f);
    float bd = boss_dist();
    boss.shake = boss.shk * clampf(1.0f - bd / 36.0f, 0, 1);
    if (boss.dead) { /* yenildi: arena ortasindaki portal */
        if (fin.stage >= 2) return; /* portal patladi */
        int cx = boss.cx, cz = boss.cz;
        int inside = pl.x > cx - 1 && pl.x < cx + 2 && pl.z > cz - 0.3f && pl.z < cz + 1.3f && pl.y > boss.cy - 0.6f && pl.y < boss.cy + 4;
        if (!inside) { zp_latch = 0; zp_t = fmaxf(0, zp_t - dt * 2); }
        else if (!zp_latch) {
            if (zp_t == 0) snd(SN_PORTAL, 1.0f, 0.9f);
            zp_t += dt;
            if (zp_t >= 1.6f) { travel(); zp_t = 0; zp_latch = 1; }
        }
        return;
    }
    switch (boss.state) {
    case BS_SLEEP:
        boss.rise = 0; boss.alert = fmaxf(0, boss.alert - dt * 0.2f);
        boss.snore -= dt;
        if (boss.snore <= 0) { boss.snore = 6 + rndf() * 4; snd_at(SN_GROAN, boss.x, boss.y + 0.8f, boss.z, 0.9f, 0.32f); }
        if (!boss.told && bd < 24) { boss.told = 1; say("KARANLIKTA BIR SEY HORLUYOR..."); }
        boss_push();
        if (boss.alert >= 1.0f) boss_wake();
        break;
    case BS_WAKE:
        boss.t += dt; boss.rise = clampf(boss.t / 3.6f, 0, 1);
        boss.shk = fmaxf(boss.shk, 0.1f + 0.35f * (1 - boss.rise));
        if ((int)(boss.t / 0.3f) != (int)((boss.t - dt) / 0.3f))
            spawn_particles((int)boss.x + (int)(rnd() % 5) - 2, boss.cy - 1, (int)boss.z + (int)(rnd() % 5) - 2, DARKROCK);
        boss_push();
        if (boss.t >= 3.6f) {
            snd(SN_ROAR, 0.8f, 0.9f);
            boss.state = BS_HUNT; boss.t = 0; boss.heard = 0; boss.quiet = 0; boss.wander = 0; boss.cool = 2.0f;
        }
        break;
    case BS_HUNT: { /* uyanik: arenada dolasir, dinler */
        boss.rise = 1; boss.quiet += dt; boss.heard = fmaxf(0, boss.heard - dt * 0.15f);
        boss.wander -= dt;
        if (boss.wander <= 0) {
            boss.wander = 2 + rndf() * 3;
            float a = rndf() * 2 * PI, r = rndf() * ARENA_R * 0.6f;
            boss.tx = boss.cx + .5f + cosf(a) * r; boss.tz = boss.cz + .5f + sinf(a) * r;
        }
        float dx = boss.tx - boss.x, dz = boss.tz - boss.z, d = sqrtf(dx * dx + dz * dz), spd = 0;
        if (d > 1.0f) { boss_turn(boss.tx, boss.tz, 1.6f, dt); spd = 1.5f; boss_move(-sinf(boss.yaw) * spd, -cosf(boss.yaw) * spd, dt); }
        boss_step_snd(spd, dt); boss_ground(dt); boss_smash(6); boss_push();
        if (boss.cool <= 0 && boss.heard >= 0.6f) boss_blink();
        else if (boss.quiet > 40.0f) { boss.state = BS_LEAVE; boss.sleepy = 1; }
        break; }
    case BS_BLINK: { /* cok hizli: 0.3 sn'de oyuncunun onune */
        boss.t += dt;
        float u = clampf(boss.t / 0.3f, 0, 1), e = u * u * (3 - 2 * u);
        boss.x = lerp(boss.sx, boss.tx, e); boss.z = lerp(boss.sz, boss.tz, e);
        boss_turn(pl.x, pl.z, 20.0f, dt); boss_ground(dt); boss_smash(30);
        if (boss.t >= 0.3f) {
            boss.state = BS_STARE; boss.t = 0; boss.moved = 0;
            snd_at(SN_GROAN, boss.x, boss.y + 1.0f, boss.z, 1.0f, 0.4f);
            say("KIMILDAMA...");
        }
        break; }
    case BS_STARE: { /* sadece bakar; kimildarsan savas, kimildamazsan ilgisini kaybeder */
        boss.t += dt; boss_turn(pl.x, pl.z, 10.0f, dt); boss_ground(dt); boss_push();
        float spd = sqrtf(pl.vx * pl.vx + pl.vz * pl.vz);
        if (boss.t > 0.9f && (spd > 0.9f || !pl.ground || boss.moved)) boss_start_roar();
        else if (boss.t > 7.5f) { boss.state = BS_LEAVE; boss.sleepy = 0; boss.cool = 6.0f; say("ILGISINI KAYBETTI..."); }
        break; }
    case BS_LEAVE: { /* arenanin ortasina doner */
        float tx = boss.cx + .5f, tz = boss.cz + .5f, dx = tx - boss.x, dz = tz - boss.z, d = sqrtf(dx * dx + dz * dz) + 0.001f;
        float spd = d > 1.5f ? 7.0f : 0.0f;
        boss_turn(tx, tz, 4.0f, dt); boss_move(dx / d * spd, dz / d * spd, dt);
        boss_step_snd(spd, dt); boss_ground(dt); boss_smash(8); boss_push();
        if (d <= 1.5f) {
            if (boss.sleepy) { boss.state = BS_SETTLE; boss.t = 0; }
            else { boss.state = BS_HUNT; boss.heard = 0; boss.quiet = 0; boss.wander = 0; }
        }
        break; }
    case BS_SETTLE: /* tekrar uykuya dalar */
        boss.rise = clampf(boss.rise - dt / 2.5f, 0, 1); boss_ground(dt); boss_push();
        if (boss.rise <= 0) { boss.state = BS_SLEEP; boss.alert = 0; boss.yaw = PI; }
        break;
    case BS_ROAR:
        boss.t += dt; boss.rear = sinf(PI * clampf(boss.t / 2.6f, 0, 1));
        boss.shk = fmaxf(boss.shk, 0.7f);
        boss_turn(pl.x, pl.z, 4.0f, dt); boss_ground(dt); boss_push();
        if (boss.t >= 2.6f) { boss.state = BS_FIGHT; boss.atk = BA_NONE; boss.cool = 1.2f; boss.rear = 0; boss.far = 0; }
        break;
    case BS_FIGHT: {
        boss.rise = 1;
        float spd = 0;
        if (dc > ARENA_R + 22) { boss.far += dt; if (boss.far > 6.0f) { boss_cancel_fight(); break; } } else boss.far = 0;
        if (boss.atk == BA_NONE) {
            boss_turn(pl.x, pl.z, boss.phase2 ? 3.6f : 2.8f, dt);
            float dx = (pl.x - boss.x) / bd, dz = (pl.z - boss.z) / bd;
            float want2 = bd > 8.5f ? 1.0f : (bd < 4.5f ? -0.6f : 0.0f);
            spd = (boss.phase2 ? 4.6f : 3.6f) * want2;
            boss_move(dx * spd, dz * spd, dt);
            if (boss.cool <= 0) boss_pick_attack(bd);
            if (bd < BOSS_R + 1.0f && boss.bump <= 0 && fabsf(pl.y - boss.y) < 2.5f) { /* yaklasana toslar */
                boss.bump = 1.3f; hurt(4.0f);
                pl.vx += dx * 9; pl.vz += dz * 9; pl.vy = 5.0f;
                snd_at(SN_HIT, boss.x, boss.y + 1.0f, boss.z, 1.0f, 0.6f);
            }
        } else if (boss.atk == BA_LASER) boss_laser(dt);
        else if (boss.atk == BA_REV) boss_rev(dt);
        else if (boss.atk == BA_RUSH) boss_rush(dt);
        else { /* BA_REST: durup soluklanir */
            boss.at += dt;
            if (boss.at >= boss.restLen) {
                boss.atk = BA_NONE; boss.vuln = 0;
                boss.cool = boss.phase2 ? 1.0f + rndf() * 0.8f : 1.6f + rndf() * 1.2f;
            }
        }
        if (boss.atk != BA_RUSH) { boss_step_snd(spd, dt); boss_smash(14); boss_push(); }
        boss_ground(dt);
        break; }
    case BS_DEAD:
        boss.t += dt; boss.shk = fmaxf(boss.shk, 0.6f);
        if ((int)(boss.t / 0.12f) != (int)((boss.t - dt) / 0.12f))
            spawn_particles((int)boss.x + (int)(rnd() % 5) - 2, (int)boss.y + (int)(rnd() % 3), (int)boss.z + (int)(rnd() % 5) - 2, DARKROCK);
        if (boss.t >= 4.5f) {
            boss.dead = 1;
            snd_at(SN_BOOM, boss.x, boss.y + 1.0f, boss.z, 1.0f, 0.7f);
            if (mode == 1) {
                for (int i = 0; i < 5; i++) spawn_item(INGOT_I, boss.x, boss.y + 1.5f, boss.z, rndf() * 4 - 2, 5, rndf() * 4 - 2, 0.5f);
                for (int i = 0; i < 3; i++) spawn_item(drop_of(DIAMOND), boss.x, boss.y + 1.5f, boss.z, rndf() * 4 - 2, 5, rndf() * 4 - 2, 0.5f);
            }
            boss_open_portal();
            say("PORTAL ACILDI! GIR VE EVE DON");
        }
        break;
    }
}

/* ================= FINAL =================
 * 1) Boss yenilince arena portalina KEYCORE (anahtar cekirdegi) atilir:
 *    1. cekirdek -> ekran sallanir, portal bozulur (parazit yapar, yine de girilebilir)
 *    2. cekirdek -> portal patlar, ekran sallanir, dunya KENARLARDAN baslayarak merkeze dogru yok olur (sonunda ortada kacacak yer kalmaz),
 *                   oyuncu asagi duser ve VOID boyutuna gecer
 * 2) VOID: parca parca yuzen adalar. Bir sure sonra KARA SEYTAN (dev kafa + iki el) gelir. */
static void fin_remove_portal(void) {
    int cx = boss.cx, cz = boss.cz, y0 = boss.cy;
    for (int x = -2; x <= 2; x++)
        for (int y = 0; y <= 4; y++) sb(cx + x, y0 + y, cz, AIR);
    for (int i = 0; i < 24; i++) spawn_particles(cx - 2 + (int)(rnd() % 5), y0 + (int)(rnd() % 5), cz, FRAME);
}
/* arena merkezinden dunyanin en uzak kosesine uzaklik: yikilis buradan (kenarlardan) baslar */
static float collapse_rmax(void) {
    float cxp = boss.cx + 0.5f, czp = boss.cz + 0.5f, m = 0;
    for (int i = 0; i < 4; i++) {
        float x = (i & 1) ? (float)WX : 0.0f, z = (i & 2) ? (float)WZ : 0.0f;
        float dx = x - cxp, dz = z - czp, d = sqrtf(dx * dx + dz * dz);
        if (d > m) m = d;
    }
    return m + 4.0f;
}
static void finale_core(void) {
    if (fin.stage == 0) { /* 1. cekirdek: portal bozulur */
        fin.stage = 1; fin.cd = 2.4f; fin.glitch = 0.6f; fin.shake = 1.0f; fin.rumbleT = 1.5f;
        snd(SN_RUMBLE, 1.0f, 0.8f); snd(SN_ROAR, 0.7f, 1.6f); snd(SN_FUSE, 1.0f, 0.4f);
        say("PORTAL BOZULUYOR...");
    } else if (fin.stage == 1) { /* 2. cekirdek: portal patlar, dunya yikilir */
        fin.stage = 2; fin.t = 0; fin.fallT = 0; fin.cd = 99.0f; fin.flash = 1.0f; fin.shake = 1.0f; fin.rumbleT = 0; fin.glitch = 0; fin.told = 0;
        fin.rmax = collapse_rmax(); fin.ringR = fin.rmax;
        flying = 0;
        fin_remove_portal();
        snd(SN_BOOM, 1.0f, 0.55f); snd(SN_BOOM, 1.0f, 0.85f); snd(SN_ROAR, 1.0f, 0.5f);
        float dx = pl.x - (boss.cx + .5f), dz = pl.z - (boss.cz + .5f), d = sqrtf(dx * dx + dz * dz) + 0.001f;
        if (d < 14.0f) { float k = 1.0f - d / 14.0f; pl.vx += dx / d * 14.0f * k; pl.vz += dz / d * 14.0f * k; pl.vy += 6.0f * k; pl.ground = 0; }
        say("DUNYA KENARLARDAN YOK OLUYOR!");
    }
}
/* rin < mesafe <= rout halkasindaki butun sutunlari siler: arena merkezine uzak olan (kenarlar) once gider,
 * halka disaridan ice dogru kuculur. Kenar duzensiz kemirilir (sutun basina kucuk sapma). */
static void fin_collapse_in(float rin, float rout) {
    float cxp = boss.cx + 0.5f, czp = boss.cz + 0.5f;
    int n = 0;
    for (int z = 0; z < WZ; z++)
        for (int x = 0; x < WX; x++) {
            float dx = x + .5f - cxp, dz = z + .5f - czp;
            float d = sqrtf(dx * dx + dz * dz) + (float)(hsh(x, 7, z) % 100) * 0.03f; /* 0..3 blok sapma */
            if (d <= rin || d > rout) continue;
            float px = x + .5f - pl.x, pz = z + .5f - pl.z, pd = px * px + pz * pz;
            int top = topy[x + WX * z];
            if (top >= 0 && pd < 40.0f * 40.0f && (n++ % 4) == 0) spawn_particles(x, top, z, gb(x, top, z));
            for (int y = 0; y < WY; y++) world[IDX(x, y, z)] = AIR;
            update_top(x, z);
            mark_box(x - 1, 0, z - 1, x + 1, WY - 1, z + 1, pd < 36.0f * 36.0f);
        }
}
static void void_land(void) { /* VOID'e ilk inis: hasarsiz carpma efekti */
    snd(SN_BOOM, 1.0f, 0.65f); snd(SN_RUMBLE, 0.9f, 0.7f);
    fin.shake = 1.0f;
    for (int i = 0; i < 14; i++) spawn_particles((int)floorf(pl.x) + (int)(rnd() % 5) - 2, (int)floorf(pl.y) - 1, (int)floorf(pl.z) + (int)(rnd() % 5) - 2, DARKROCK);
    /* VOID'e ilk inista hasar yok: yalnizca ses, sarsinti ve toz efekti */
}
static void enter_void(void) {
    void_done = 1; fin.stage = 0; fin.t = 0; fin.fallT = 0; fin.softland = 1; fin.cd = 0;
    fall_land_all();
    gen_void();
    cur_dim = 3; world = worlds[1];
    for (int z = 0; z < WZ; z++) for (int x = 0; x < WX; x++) update_top(x, z);
    reset_entities(); rebuild_all(); sim_rescan();
    boss.on = 0;
    memset(&dev, 0, sizeof(dev)); void_t = 0;
    pl.x = VOID_X + 0.5f + (rndf() - 0.5f) * 6.0f; pl.z = VOID_Z + 0.5f + (rndf() - 0.5f) * 6.0f; pl.y = VOID_Y + 26.0f;
    pl.vx = pl.vz = 0; pl.vy = -3.0f; pl.ground = 0;
    yaw = PI; pitch = 0.15f;
    flying = 0; zp_latch = 1; zp_t = 0; portal_latch = 1; portal_t = 0;
    fade_in = 1.0f; fin.shake = 0.5f;
    snd(SN_PORTAL, 1.0f, 0.5f);
    sayw("VOID...");
}

/* ---- KARA SEYTAN: yalnizca dev bir kafa ve iki el ---- */
#define DEVIL_HANDS_T 8.0f   /* eller ilk 8 sn'de karanliktan yukselir */
#define DEVIL_HEAD_T 9.0f    /* kafa 9. sn'de, ellerden SONRA yukselmeye baslar (10 sn surer) */
static void devil_rest(int h, float *ox, float *oy, float *oz) {
    float side = h ? 1.0f : -1.0f, w = dev.yaw;
    float fx = -sinf(w), fz = -cosf(w), rx = cosf(w), rz = -sinf(w);
    float hr = sm(clampf(dev.t / DEVIL_HANDS_T, 0.0f, 1.0f));
    *ox = dev.x + rx * side * 36.0f + fx * 16.0f;
    *oy = VOID_Y + 28.0f + sinf(gt * 0.4f) * 2.0f - (1.0f - hr) * 90.0f - 17.0f + sinf(gt * 0.9f + h * 2.1f) * 2.5f;
    *oz = dev.z + rz * side * 36.0f + fz * 16.0f;
}
static float devil_ground(float x, float z) {
    int bx = (int)floorf(x), bz = (int)floorf(z);
    for (int y = (int)floorf(pl.y) + 12; y >= 0; y--)
        if (inb(bx, y, bz) && solid_b(gb(bx, y, bz))) return y + 1.0f;
    return pl.y - 6.0f;
}
static void devil_start(int resumed) {
    memset(&dev, 0, sizeof(dev));
    dev.on = 1; dev.started = 1; dev.told = 1; dev.hp = DEVIL_HP;
    dev.t = resumed ? 30.0f : 0.0f; dev.rise = resumed ? 1.0f : 0.0f; dev.rr = resumed; dev.tcool = (float)resumed;
    dev.cool = resumed ? 3.0f : 5.0f;
    dev.x = pl.x; dev.z = pl.z + (resumed ? 70.0f : 105.0f); dev.y = VOID_Y + 28.0f - (resumed ? 0.0f : 90.0f);
    dev.yaw = 0;
    dev.hx = dev.x; dev.hy = dev.y; dev.hz = dev.z; dev.hyaw = dev.yaw; dev.hcool = resumed ? 9.0f : 11.0f;
    for (int i = 0; i < 2; i++) devil_rest(i, &dev.h[i][0], &dev.h[i][1], &dev.h[i][2]);
    if (!resumed) { snd(SN_ROAR, 1.0f, 0.4f); snd(SN_RUMBLE, 1.0f, 0.5f); say("KARA SEYTAN GELIYOR..."); }
}
static void devil_impact(void) { /* el yere iner: hasar, sarsinti ve ada kirilir */
    float x = dev.ax, z = dev.az, gy = dev.gy;
    snd(SN_BOOM, 1.0f, 0.6f); snd(SN_RUMBLE, 0.8f, 1.1f);
    fin.shake = 1.0f; dev.roar = 1.0f;
    float dx = pl.x - x, dz = pl.z - z, d = sqrtf(dx * dx + dz * dz) + 0.001f;
    if (d < 4.8f && fabsf(pl.y - gy) < 5.0f) {
        hurt(7.0f);
        pl.vx = dx / d * 12.0f; pl.vz = dz / d * 12.0f; pl.vy = 9.0f; pl.ground = 0;
    }
    int cx = (int)floorf(x), cy = (int)floorf(gy) - 1, cz = (int)floorf(z);
    for (int ddy = -3; ddy <= 3; ddy++)
        for (int ddz = -3; ddz <= 3; ddz++)
            for (int ddx = -3; ddx <= 3; ddx++) {
                if (ddx * ddx + ddy * ddy + ddz * ddz > 10) continue;
                u8 b = gb(cx + ddx, cy + ddy, cz + ddz);
                if (b == AIR || unbreakable(b)) continue;
                if (((ddx + ddy + ddz) & 3) == 0) spawn_particles(cx + ddx, cy + ddy, cz + ddz, b);
                sb(cx + ddx, cy + ddy, cz + ddz, AIR);
            }
}
static void devil_die(void) {
    dev.dead = 1; dev.deadT = 0; dev.atk = 0; dev.roar = 1.0f; dev.boost = 0;
    dev.hs = HS_STUN; dev.wave = 0; dev.hvx = dev.hvy = dev.hvz = 0; /* agzinda tuttuysa birakir */
    devil_beaten = 1; can_fly = 1; /* ucma gucu kazanildi; Seytan bir daha gelmez */
    snd(SN_ROAR, 1.0f, 0.35f); snd(SN_BOOM, 1.0f, 0.5f); snd(SN_RUMBLE, 1.0f, 0.4f);
    fin.shake = 1.0f;
    say("KARA SEYTAN YENILDI!");
}
static void devil_spit(void) { /* agizdaki oyuncu kurtulur: kafa geri sarsilir ve sersemler */
    float fx = -sinf(dev.hyaw), fz = -cosf(dev.hyaw);
    pl.vx = fx * 8.0f; pl.vz = fz * 8.0f; pl.vy = 7.0f; pl.ground = 0;
    dev.hs = HS_STUN; dev.ht = 0; dev.hroar = 1; dev.sx = dev.hx; dev.sy = dev.hy; dev.sz = dev.hz;
    dev.tx = pl.x - fx * (HEAD_FRONT + 5.0f); dev.ty = pl.y + eyeH + HEAD_DROP - 1.5f; dev.tz = pl.z - fz * (HEAD_FRONT + 5.0f);
    dev.wave = 1.0f; fin.shake = 1.0f; snd(SN_BOOM, 1.0f, 1.2f); snd(SN_ROAR, 0.9f, 1.4f);
}
static void devil_hit(int h, float dmg) {
    if (!dev.on || dev.dead || dev.rise < 1.0f) return;
    float px, py, pz;
    if (h == 2) { /* kafa */
        if (dev.hs == HS_FLY) { /* zamaninda vurus: kafa geri sarsilir */
            dev.hs = HS_STUN; dev.ht = 0; dev.hroar = 1; dev.sx = dev.hx; dev.sy = dev.hy; dev.sz = dev.hz;
            float fx = -sinf(dev.hyaw), fz = -cosf(dev.hyaw);
            dev.tx = pl.x - fx * (HEAD_FRONT + 5.0f); dev.ty = pl.y + eyeH + HEAD_DROP - 1.5f; dev.tz = pl.z - fz * (HEAD_FRONT + 5.0f);
            dev.wave = 1.0f; fin.shake = 1.0f; snd(SN_BOOM, 1.0f, 1.2f); snd(SN_ROAR, 0.8f, 1.5f);
        } else if (dev.hs == HS_GRAB) { /* agizdayken her vurus seni biraz ozgur birakir */
            dev.gp++; dmg *= 0.6f; fin.shake = 0.9f;
            if (dev.gp >= GRAB_NEED) devil_spit();
        } else if (dev.hs == HS_STUN) dmg *= 0.75f;
        else return;
        float fx = -sinf(dev.hyaw), fz = -cosf(dev.hyaw);
        px = dev.hx + fx * HEAD_FRONT; py = dev.hy - 4.0f; pz = dev.hz + fz * HEAD_FRONT;
    } else {
        int weak = dev.atk == 3 && dev.hand == h && dev.at <= 3.2f;  /* yere inip yatan el en savunmasiz */
        if (!weak) dmg *= 0.5f;
        px = dev.h[h][0]; py = dev.h[h][1] + 2.0f; pz = dev.h[h][2];
    }
    dev.hp -= dmg; dev.hurt = 0.2f; dev.hhand = h;
    snd(SN_HIT, 1.0f, 0.5f); snd(SN_HIT, 0.8f, 0.9f);
    for (int i = 0; i < 4; i++)
        spawn_particles((int)floorf(px) + (int)(rnd() % 7) - 3, (int)floorf(py), (int)floorf(pz) + (int)(rnd() % 7) - 3, DARKROCK);
    if (dev.hp <= 0) { dev.hp = 0; devil_die(); return; }
    if (!dev.phase2 && dev.hp <= DEVIL_HP * 0.5f) { /* ikinci evre: biraz hizlanir */
        dev.phase2 = 1; dev.roar = 1.0f; fin.shake = 1.0f;
        snd(SN_ROAR, 1.0f, 0.5f);
        say("KARA SEYTAN OFKELENDI!");
    }
}
/* isin - yon yaw'ina gore donmus kutu; carparsa *t = giris mesafesi (en cok tmax) */
static int devil_box_ray(float cx, float cy, float cz, float w, const float *lo, const float *hi, float tmax, float *t) {
    float dx, dy, dz; look_dir(&dx, &dy, &dz);
    float rx = cosf(w), rz = -sinf(w), fx = -sinf(w), fz = -cosf(w);
    float ox = pl.x - cx, oy = pl.y + eyeH - cy, oz = pl.z - cz;
    float o[3] = { ox * rx + oz * rz, oy, ox * fx + oz * fz };
    float d[3] = { dx * rx + dz * rz, dy, dx * fx + dz * fz };
    float t0 = 0, t1 = tmax;
    for (int i = 0; i < 3; i++) {
        if (fabsf(d[i]) < 1e-6f) { if (o[i] < lo[i] || o[i] > hi[i]) return 0; continue; }
        float a = (lo[i] - o[i]) / d[i], b = (hi[i] - o[i]) / d[i];
        if (a > b) { float s_ = a; a = b; b = s_; }
        if (a > t0) t0 = a;
        if (b < t1) t1 = b;
        if (t0 > t1) return 0;
    }
    *t = t0;
    return 1;
}
/* nisan isini ellerin ve (saldirirken/sersemken) kafanin kutusuna atar; en yakinini verir: 0,1 = el, 2 = kafa */
static int devil_ray(float reach, float *dist, int *which) {
    if (cur_dim != 3 || !dev.on || dev.dead || dev.rise < 1.0f) return 0;
    if (dev.hs == HS_GRAB) { *which = 2; *dist = 0.5f; return 1; } /* agizdayken her R vurusu sayilir */
    static const float lo[3] = {-7.5f, -3.0f, -18.0f}, hi[3] = {7.5f, 2.7f, 22.5f};
    static const float hlo[3] = {-15.0f, -35.0f, -11.0f}, hhi[3] = {14.0f, 19.0f, HEAD_FRONT + 1.5f};
    int best = 0; float bt = reach, t;
    for (int h = 0; h < 2; h++)
        if (devil_box_ray(dev.h[h][0], dev.h[h][1], dev.h[h][2], dev.yaw, lo, hi, bt, &t)) { bt = t; best = 1; *which = h; }
    if ((dev.hs == HS_FLY || dev.hs == HS_STUN) &&
        devil_box_ray(dev.hx, dev.hy, dev.hz, dev.hyaw, hlo, hhi, best ? bt : HEAD_REACH, &t)) { bt = t; best = 1; *which = 2; }
    if (best) *dist = bt;
    return best;
}
static void devil_dying(float dt) { /* yenilen Seytan karanliga gomulur; sen ucma gucuyle VOID'de kalirsin */
    dev.deadT += dt;
    if (dev.hurt > 0) dev.hurt -= dt;
    fin.shake = fmaxf(fin.shake, 0.45f);
    dev.roar = fmaxf(0.0f, 1.0f - dev.deadT * 0.25f);
    dev.y -= (3.0f + dev.deadT * 3.0f) * dt;
    dev.hy -= (3.0f + dev.deadT * 3.0f) * dt;
    for (int i = 0; i < 2; i++) dev.h[i][1] -= (5.0f + dev.deadT * 4.0f) * dt;
    if (dev.deadT > 6.5f) { /* beyaz isik: Seytan yok olur, ucma gucu uyanir (yeryuzune DONULMEZ) */
        fin.flash = 1.0f; fin.shake = 0;
        memset(&dev, 0, sizeof(dev));
        flying = 1; pl.vy = 0; pl.ground = 0; sprint = 0;
        if (add_item(EARTHCORE, 1)) spawn_item(EARTHCORE, pl.x, pl.y + 1.0f, pl.z, 0, 2.0f, 0, 0.5f); /* odul: dunya cekirdegi (envanter doluysa yere duser) */
        snd(SN_PORTAL, 1.0f, 1.6f);
        sayw("UCMA GUCU + DUNYA CEKIRDEGI KAZANDIN!");
    }
}
static void devil_head_lock(void) { /* hedef: oyuncunun gozu agzin tam icinde kalsin */
    float dx = pl.x - dev.hx, dz = pl.z - dev.hz, d = sqrtf(dx * dx + dz * dz) + 0.001f;
    dx /= d; dz /= d;
    dev.tx = pl.x - dx * MOUTH_Z; dev.ty = pl.y + eyeH + HEAD_DROP; dev.tz = pl.z - dz * MOUTH_Z;
    dev.hyaw = atan2f(-dx, -dz);
}
static int devil_bite(void) { /* 1: oyuncu agiza yakalandi */
    float fx = -sinf(dev.hyaw), fz = -cosf(dev.hyaw);
    float mx = dev.hx + fx * MOUTH_Z, my = dev.hy - HEAD_DROP, mz = dev.hz + fz * MOUTH_Z;
    float dx = pl.x - mx, dz = pl.z - mz;
    snd(SN_BOOM, 1.0f, 0.7f); snd(SN_ROAR, 0.8f, 1.3f); fin.shake = 1.0f; dev.roar = 0.9f; dev.wave = 1.0f;
    if (dx * dx + dz * dz < 5.8f * 5.8f && fabsf(pl.y + eyeH - my) < 7.5f) { /* yakalandin: agzinda tutar */
        hurt(4.0f); snd(SN_BURP, 1.0f, 0.4f);
        dev.hs = HS_GRAB; dev.ht = 0; dev.gp = 0; dev.gtm = 0; dev.gd = 0;
        dev.sx = dev.hx; dev.sy = dev.hy; dev.sz = dev.hz;
        pl.vx = pl.vy = pl.vz = 0; flying = 0; sprint = 0;
        return 1;
    }
    return 0;
}
static void devil_head_update(float dt, float sk) {
    if (dev.hs == HS_IDLE) { /* eski yerinde */
        dev.hx = dev.x; dev.hy = dev.y; dev.hz = dev.z; dev.hyaw = dev.yaw;
        if (dev.rise < 1.0f) return;
        if (dev.hcool > 0) dev.hcool -= dt * sk;
        if (dev.hcool <= 0 && dev.atk == 0) { /* eller bosta: kafa sarj olmaya baslar (uyari yazisi yok) */
            dev.hs = HS_CHARGE; dev.ht = 0;
            snd(SN_CHARGE, 1.0f, 0.35f); snd(SN_RUMBLE, 1.0f, 0.7f);
        }
        return;
    }
    dev.ht += dt;
    if (dev.hs == HS_CHARGE) { /* geri cekilip titrer, enerji toplar */
        float k = clampf(dev.ht * sk / HEAD_CHARGE_T, 0, 1);
        float dx = pl.x - dev.x, dz = pl.z - dev.z, d = sqrtf(dx * dx + dz * dz) + 0.001f;
        dx /= d; dz /= d;
        dev.hyaw = atan2f(-dx, -dz);
        float tr = 0.9f + 2.4f * k; /* titreme siddeti: sarj arttikca guclenir */
        dev.hyaw += sinf(gt * 63.0f) * 0.07f * (0.4f + k);
        dev.hx = dev.x - dx * 10.0f * sm(k) + (sinf(gt * 71.0f) + 0.6f * sinf(gt * 37.0f)) * tr * 0.7f;
        dev.hy = dev.y + (sinf(gt * 59.0f) + 0.5f * sinf(gt * 83.0f)) * tr * 0.6f;
        dev.hz = dev.z - dz * 10.0f * sm(k) + (sinf(gt * 47.0f) + 0.6f * sinf(gt * 91.0f)) * tr * 0.5f;
        dev.roar = 0.0f;
        fin.shake = fmaxf(fin.shake, 0.45f + 0.4f * k);
        if (floorf(dev.ht * 3.5f) != floorf((dev.ht - dt) * 3.5f)) { /* surekli bagirma */
            snd(SN_CHARGE, 0.9f, 0.5f + 0.9f * k); snd(SN_RUMBLE, 0.8f, 0.6f + 0.4f * k); /* bagirma yok: yukselen enerji / guruldama sesi */
        }
        if (k >= 1.0f) { /* ani hucum */
            dev.hs = HS_FLY; dev.ht = 0; dev.fsp = 14.0f; dev.wave = 1.0f; devil_head_lock();
            snd(SN_ROAR, 1.0f, 0.75f); snd(SN_LASER, 0.9f, 0.5f); snd(SN_BOOM, 0.8f, 0.6f); fin.shake = 1.0f;
        }
    } else if (dev.hs == HS_FLY) { /* sudden ve hizli: ilk anlarda hafifce izler, sonra yonu kilitlenir */
        if (dev.ht < 0.45f) devil_head_lock();
        float dx = dev.tx - dev.hx, dy = dev.ty - dev.hy, dz = dev.tz - dev.hz, d = sqrtf(dx * dx + dy * dy + dz * dz) + 0.001f;
        dev.fsp = fminf(dev.fsp + 320.0f * dt, fminf(78.0f * sk, 105.0f)); /* cok hizli hucum */
        float step = dev.fsp * dt;
        dev.roar = 1.0f;
        fin.shake = fmaxf(fin.shake, 0.45f);
        if (floorf(dev.ht * 6.0f) != floorf((dev.ht - dt) * 6.0f)) snd(SN_ROAR, 1.0f, 0.8f + rndf() * 0.3f); /* bagirarak gelir */
        if (d <= step + 0.05f || dev.ht > 5.0f) {
            dev.hx = dev.tx; dev.hy = dev.ty; dev.hz = dev.tz;
            if (!devil_bite()) { dev.hs = HS_BACK; dev.ht = 0; dev.hroar = 0; }
        } else { dev.hx += dx / d * step; dev.hy += dy / d * step; dev.hz += dz / d * step; }
    } else if (dev.hs == HS_GRAB) { /* agizda tutar: ciger, seni yavasca sindirir */
        dev.gtm += dt;
        float fx = -sinf(dev.hyaw), fz = -cosf(dev.hyaw);
        dev.hx = dev.sx + sinf(gt * 2.1f) * 0.8f; dev.hy = dev.sy + sinf(gt * 3.3f) * 0.6f; dev.hz = dev.sz + cosf(gt * 1.9f) * 0.8f;
        pl.x = dev.hx + fx * MOUTH_Z; pl.z = dev.hz + fz * MOUTH_Z; pl.y = dev.hy - HEAD_DROP - eyeH;
        pl.vx = pl.vy = pl.vz = 0; flying = 0; sprint = 0;
        fin.shake = fmaxf(fin.shake, 0.3f);
        float rate = fmaxf(0.45f, 0.9f - dev.gtm * 0.05f); /* zamanla hizlanan sindirim */
        dev.gd += dt;
        if (dev.gd >= rate) { dev.gd = 0; hurt(1.0f); dev.hp = fminf(DEVIL_HP, dev.hp + 8.0f); /* seni sindirdikce iyilesir */
            snd(SN_BURP, 0.7f, 0.45f + rndf() * 0.2f); snd(SN_RUMBLE, 0.5f, 1.3f); }
        if (state != ST_PLAY) { dev.hs = HS_IDLE; dev.hcool = 8.0f; dev.gp = 0; }
        else if (mode == 0 && dev.gtm > 9.0f) devil_spit(); /* yaratici modda olunmez: zamanla birakir */
    } else if (dev.hs == HS_STUN) { /* once sertce geri sicrar, sonra onunde sersem sersem sallanir */
        float k = sm(clampf(dev.ht / 0.9f, 0, 1));
        float jolt = dev.ht < 0.5f ? sinf(dev.ht / 0.5f * PI) * 7.0f : 0.0f;
        float shk = 2.2f * fmaxf(0.0f, 1.0f - dev.ht / HEAD_STUN_T);
        float fx = -sinf(dev.hyaw), fz = -cosf(dev.hyaw), rx = cosf(dev.hyaw), rz = -sinf(dev.hyaw);
        float wob = sinf(dev.ht * 17.0f) * shk;
        dev.hx = lerp(dev.sx, dev.tx, k) - fx * jolt + rx * wob;
        dev.hy = lerp(dev.sy, dev.ty, k) + sinf(dev.ht * 11.0f) * shk * 0.4f;
        dev.hz = lerp(dev.sz, dev.tz, k) - fz * jolt + rz * wob;
        if (dev.ht >= HEAD_STUN_T) { dev.hs = HS_BACK; dev.ht = 0; }
    } else if (dev.hs == HS_BACK) { /* eski yerine doner */
        float dx = dev.x - dev.hx, dy = dev.y - dev.hy, dz = dev.z - dev.hz, d = sqrtf(dx * dx + dy * dy + dz * dz);
        float step = (22.0f + dev.ht * 30.0f) * dt;
        dev.hyaw += wrapa(dev.yaw - dev.hyaw) * clampf(dt * 3.0f, 0, 1);
        if (d <= step + 0.5f) {
            dev.hx = dev.x; dev.hy = dev.y; dev.hz = dev.z; dev.hyaw = dev.yaw; dev.ht = 0;
            if (dev.hroar) { /* yerine donunce bagirir */
                dev.hs = HS_ROAR; dev.roar = 1.0f; fin.shake = 1.0f;
                snd(SN_ROAR, 1.0f, 0.45f); snd(SN_ROAR, 0.7f, 0.65f); snd(SN_RUMBLE, 1.0f, 0.6f);
            } else { dev.hs = HS_IDLE; dev.hcool = 12.0f + rndf() * 6.0f; dev.cool = fmaxf(dev.cool, 1.5f); }
        } else { dev.hx += dx / d * step; dev.hy += dy / d * step; dev.hz += dz / d * step; }
    } else { /* HS_ROAR */
        dev.hx = dev.x + sinf(gt * 50.0f) * 0.7f; dev.hy = dev.y + sinf(gt * 43.0f) * 0.5f; dev.hz = dev.z; dev.hyaw = dev.yaw;
        dev.roar = 1.0f; fin.shake = fmaxf(fin.shake, 0.55f);
        if (dev.ht >= HEAD_ROAR_T) {
            dev.hs = HS_IDLE; dev.hroar = 0; dev.boost = HEAD_BOOST_T;
            dev.hcool = 12.0f + rndf() * 6.0f; dev.cool = 1.0f;
        }
    }
}
static void devil_update(float dt) {
    if (!dev.on) return;
    dev.t += dt;
    if (dev.dead) { devil_dying(dt); return; }
    if (dev.hurt > 0) dev.hurt -= dt;
    float bk = dev.boost > 0 ? HEAD_BOOST_K : 1.0f; /* kukremeden sonra kisa sure biraz hizli */
    if (dev.boost > 0) dev.boost -= dt;
    float sk = (dev.phase2 ? 1.25f : 1.0f) * bk;
    dev.rise = clampf((dev.t - DEVIL_HEAD_T) / 10.0f, 0, 1); /* kafa: ellerden sonra */
    float rs = sm(dev.rise);
    float dist = lerp(105.0f, 62.0f, sm(clampf((dev.t - 6.0f) / 50.0f, 0, 1))); /* yavasca yaklasir */
    float tx = pl.x * 0.6f + (VOID_X + 0.5f) * 0.4f + sinf(gt * 0.23f) * 8.0f;
    dev.x += (tx - dev.x) * clampf(dt * 0.8f, 0, 1);
    dev.z = pl.z + dist;
    dev.y = VOID_Y + 28.0f + sinf(gt * 0.4f) * 2.0f - (1.0f - rs) * 90.0f; /* asagidan yukselir */
    float want = atan2f(-(pl.x - dev.x), -(pl.z - dev.z));
    dev.yaw += wrapa(want - dev.yaw) * clampf(dt * 1.5f, 0, 1);
    if (dev.roar > 0) dev.roar -= dt * 0.8f;
    if (dev.rise < 1.0f) {
        float shk = dev.t < DEVIL_HEAD_T ? 0.15f + 0.15f * sm(clampf(dev.t / DEVIL_HANDS_T, 0.0f, 1.0f)) : 0.25f + 0.35f * (1.0f - dev.rise);
        fin.shake = fmaxf(fin.shake, shk);
    }
    if (!dev.tcool && dev.t >= DEVIL_HANDS_T - 0.5f) { /* eller yukseldi: alcak gumbuldeme, sonra kafa gelir */
        dev.tcool = 1; fin.shake = 0.8f;
        snd(SN_RUMBLE, 1.0f, 0.55f); snd(SN_CHARGE, 0.8f, 0.4f);
    }
    if (!dev.rr && dev.rise >= 0.95f) { dev.rr = 1; dev.roar = 1.0f; fin.shake = 1.0f; snd(SN_ROAR, 1.0f, 0.45f); snd(SN_BOOM, 0.8f, 0.5f); }
    int a = dev.atk, h = dev.hand;
    for (int i = 0; i < 2; i++) { /* saldirmayan el dinlenme konumunu izler */
        if (a != 0 && i == h) continue;
        float rx, ry, rz; devil_rest(i, &rx, &ry, &rz);
        float k = clampf(dt * 2.4f, 0, 1);
        dev.h[i][0] += (rx - dev.h[i][0]) * k; dev.h[i][1] += (ry - dev.h[i][1]) * k; dev.h[i][2] += (rz - dev.h[i][2]) * k;
    }
    { /* kafa hizi (iz efekti icin) ve sok dalgasi */
        float px0 = dev.hx, py0 = dev.hy, pz0 = dev.hz;
        devil_head_update(dt, sk);
        if (dt > 0.0001f) { dev.hvx = (dev.hx - px0) / dt; dev.hvy = (dev.hy - py0) / dt; dev.hvz = (dev.hz - pz0) / dt; }
        if (dev.wave > 0) dev.wave -= dt * 1.5f;
    }
    if (dev.rise < 1.0f) return;
    if (a == 0) {
        if (dev.hs != HS_IDLE || dev.hcool <= 0) return; /* kafa saldirirken eller bekler */
        dev.cool -= dt;
        if (dev.cool <= 0) { /* bir el oyuncuya uzanir */
            dev.atk = 1; dev.hand ^= 1; dev.at = 0; dev.ax = pl.x; dev.az = pl.z;
            snd(SN_CHARGE, 1.0f, 0.5f); dev.roar = 0.8f;
        }
        return;
    }
    float *hp = dev.h[dev.hand];
    if (a == 1) { /* nisan: hedef oyuncuyu GECIKMELI izler -> kosarak kacilabilir */
        dev.at += dt * bk;
        float k = clampf(dt * 0.9f * sk, 0, 1);
        dev.ax += (pl.x - dev.ax) * k; dev.az += (pl.z - dev.az) * k;
        dev.gy = devil_ground(dev.ax, dev.az);
        float ty = pl.y + 12.0f, dx = dev.ax - hp[0], dy = ty - hp[1], dz = dev.az - hp[2];
        float d = sqrtf(dx * dx + dy * dy + dz * dz) + 0.001f, sp = fminf(d * 1.0f, 12.0f) * sk; /* YAVAS uzanir */
        hp[0] += dx / d * sp * dt; hp[1] += dy / d * sp * dt; hp[2] += dz / d * sp * dt;
        float hd = sqrtf(dx * dx + dz * dz);
        if ((dev.at >= 3.0f && hd < 4.0f && fabsf(dy) < 5.0f) || dev.at >= 6.0f) { dev.atk = 2; dev.at = 0; snd(SN_ROAR, 0.8f, 0.7f); }
    } else if (a == 2) { /* inis: kilitlenen noktaya hizla duser */
        dev.at += dt;
        float k = clampf(dt * 4.5f * sk, 0, 1);
        hp[0] += (dev.ax - hp[0]) * k; hp[2] += (dev.az - hp[2]) * k;
        hp[1] -= 24.0f * sk * dt;                                   /* eskiden 60: artik gozle takip edilir */
        if (hp[1] <= dev.gy + 2.0f || dev.at > 3.5f) { hp[1] = dev.gy + 2.0f; devil_impact(); dev.atk = 3; dev.at = 0; }
    } else { /* yerde bekler, sonra geri cekilir */
        dev.at += dt;
        if (dev.at > 3.0f) { /* 3 sn yerde yatar: vurma firsati */
            float rx, ry, rz; devil_rest(dev.hand, &rx, &ry, &rz);
            float dx = rx - hp[0], dy = ry - hp[1], dz = rz - hp[2], d = sqrtf(dx * dx + dy * dy + dz * dz) + 0.001f, sp = fminf(d * 0.8f + 5.0f, 16.0f) * sk;
            hp[0] += dx / d * sp * dt; hp[1] += dy / d * sp * dt; hp[2] += dz / d * sp * dt;
            if (d < 3.0f) { dev.atk = 0; dev.cool = (3.6f + rndf() * 2.0f) / sk; }
        }
    }
}

/* ================= EON: YILLAR AKAR, CEKIRDEK CURUR, ISIN SENI KARA SEYTAN YAPAR (OYUN BITER) =================
 * Kara Seytan yenildikten sonra 20 sn beklersen (DUNYA CEKIRDEGI ceplerinde) zaman hizlanir ve 10000 yil akar:
 *   - adalarin altlari obsidyene donusur, yukari dogru yayilir; yakin adalar obsidyen boyunlarla BIRLESIR,
 *     ustleri kararir, uzerlerinde obsidyen kuleler yukselir, kucuk kayalar yok olur: yer tamamen baska bir yere donusur.
 *   - sonra DUNYA CEKIRDEGI senden cikar, ortada havada asili kalir ve CURUR; kuruyunca ondan bir ISIN cikip sana carpar,
 *     KARA SEYTAN'a donusursun ve OYUN BITER.
 * Bu surece girmeden VOID'de asagi atlarsan dogrudan yeryuzune donersin; DUNYA CEKIRDEGI'ni yeryuzundeki KARANLIK DUNYA
 * PORTALINA (magara kapisinin ici) atarsan portal patlar ve karanlik dunya AYDINLIK DUNYAYA donusur (portal yerinde kalir). */
#define EC 6                         /* kaba izgara hucre boyu (ada birlestirme planlamasi) */
#define ECX (WX / EC)
#define ECZ (WZ / EC)
#define ECY ((WY + EC - 1) / EC)
#define ECN (ECX * ECY * ECZ)
#define EON_NB 12                    /* en cok kac kopru */
#define EON_NS 16                    /* en cok kac obsidyen kule */
static float eon_br[EON_NB][6], eon_brp[EON_NB]; /* kopru uc noktalari (x0,y0,z0,x1,y1,z1) ve ilerlemesi */
static int eon_nb, eon_sp[EON_NS][3], eon_sh[EON_NS], eon_spb[EON_NS], eon_ns; /* kule: taban, hedef boy, yapilan boy */

static void eon_plan(void) { /* adalari bul, yakin olanlari birlestirecek koprulerle obsidyen kuleleri planla */
    static short comp[ECN];
    static unsigned short q[ECN], sl[ECN], csz[ECN];
    static const int D[6][3] = { {1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1} };
    for (int i = 0; i < ECN; i++) { comp[i] = -1; csz[i] = 0; }
    for (int y = 0; y < WY; y++)
        for (int z = 0; z < WZ; z++) {
            const u8 *row = world + IDX(0, y, z);
            int cb = ((y / EC) * ECZ + z / EC) * ECX;
            for (int x = 0; x < WX; x++) if (row[x] != AIR) comp[cb + x / EC] = -2;
        }
    int nc = 0;
    for (int s = 0; s < ECN; s++) { /* bagli bolgeler = adalar */
        if (comp[s] != -2) continue;
        int qh = 0, qt = 0;
        q[qt++] = (unsigned short)s; comp[s] = (short)nc;
        while (qh < qt) {
            int c = q[qh++], cx = c % ECX, cz = (c / ECX) % ECZ, cy = c / (ECX * ECZ);
            csz[nc]++;
            for (int k = 0; k < 6; k++) {
                int nx = cx + D[k][0], ny = cy + D[k][1], nz = cz + D[k][2];
                if (nx < 0 || ny < 0 || nz < 0 || nx >= ECX || ny >= ECY || nz >= ECZ) continue;
                int n = (ny * ECZ + nz) * ECX + nx;
                if (comp[n] == -2) { comp[n] = (short)nc; q[qt++] = (unsigned short)n; }
            }
        }
        nc++;
    }
    int ns = 0;
    for (int s = 0; s < ECN; s++) if (comp[s] >= 0 && csz[comp[s]] >= 5) sl[ns++] = (unsigned short)s; /* yalnizca gercek adalar */
    eon_nb = 0;
    for (int tries = 0; tries < 400 && eon_nb < EON_NB && ns > 1; tries++) {
        int a = sl[rnd() % (u32)ns], ca = comp[a], best = -1;
        int ax = a % ECX, az = (a / ECX) % ECZ, ay = a / (ECX * ECZ);
        float bd = 1e9f;
        for (int j = 0; j < ns; j++) {
            int b = sl[j];
            if (comp[b] == ca) continue;
            float dx = (float)(b % ECX - ax), dy = (float)(b / (ECX * ECZ) - ay), dz = (float)((b / ECX) % ECZ - az);
            float d2 = (dx * dx + dy * dy + dz * dz) * (float)(EC * EC);
            if (d2 < bd) { bd = d2; best = b; }
        }
        if (best < 0 || bd > 56.0f * 56.0f) continue;
        float *B = eon_br[eon_nb];
        B[0] = ax * EC + EC * 0.5f; B[1] = ay * EC + EC * 0.5f; B[2] = az * EC + EC * 0.5f;
        B[3] = (best % ECX) * EC + EC * 0.5f; B[4] = (best / (ECX * ECZ)) * EC + EC * 0.5f; B[5] = ((best / ECX) % ECZ) * EC + EC * 0.5f;
        eon_brp[eon_nb++] = 0;
        int cb = comp[best];
        for (int j = 0; j < ns; j++) if (comp[sl[j]] == cb) comp[sl[j]] = (short)ca; /* birlesti: ayni ada say */
    }
    eon_ns = 0;
    for (int tries = 0; tries < 800 && eon_ns < EON_NS; tries++) { /* obsidyen kule yerleri */
        int x = 6 + (int)(rnd() % (u32)(WX - 12)), z = 6 + (int)(rnd() % (u32)(WZ - 12));
        int top = topy[x + WX * z];
        if (top < 4 || top > WY - 24 || world[IDX(x, top, z)] == AIR) continue;
        if (abs(x - VOID_X) < 12 && abs(z - VOID_Z) < 12) continue; /* cekirdegin asili kalacagi orta bos kalir */
        int ok = 1;
        for (int i = 0; i < eon_ns; i++) if (abs(x - eon_sp[i][0]) + abs(z - eon_sp[i][2]) < 14) ok = 0;
        if (!ok) continue;
        eon_sp[eon_ns][0] = x; eon_sp[eon_ns][1] = top + 1; eon_sp[eon_ns][2] = z;
        eon_sh[eon_ns] = 7 + (int)(rnd() % 10); eon_spb[eon_ns] = 0; eon_ns++;
    }
}
static u8 eon_pick(int x, int y, int z, int bottom) { /* yeni dunyanin malzemesi: altta obsidyen, ustte kararmis kaya */
    int r = (int)(hsh(x, y, z) % 100);
    if (bottom) return r < 86 ? OBSID : (r < 96 ? CRYOBS : MAGMA);
    return r < 40 ? DARKROCK : (r < 66 ? OBSID : (r < 82 ? ROCK : (r < 92 ? MAGMA : (r < 97 ? CRYOBS : GLOW))));
}
static void eon_blob(int cx, int cy, int cz, float r) { /* bosluga obsidyen / kaya topagi (kopru parcasi) */
    int R = (int)ceilf(r);
    for (int dz = -R; dz <= R; dz++)
        for (int dy = -R; dy <= R; dy++)
            for (int dx = -R; dx <= R; dx++) {
                if ((float)(dx * dx + dy * dy + dz * dz) > r * r) continue;
                int x = cx + dx, y = cy + dy, z = cz + dz;
                if (x < 1 || z < 1 || x >= WX - 1 || z >= WZ - 1 || y < 2 || y > WY - 3) continue;
                if (world[IDX(x, y, z)] != AIR) continue;
                sb(x, y, z, eon_pick(x, y, z, dy <= 0));
            }
}
static void eon_morph(float dt, float u, float scale) { /* u: 0..1 yillarin ilerlemesi */
    float kd = clampf(dt * 30.0f, 0.5f, 2.0f) * scale;
    sb_bg = 1;
    /* 1) adalarin altlari obsidyene doner, kalinlik yillarla artar */
    int budget = (int)((60 + 60 * u) * kd), lim = 1 + (int)(7 * u);
    for (int k = 0; k < 40 && budget > 0; k++) {
        int x = 2 + (int)(rnd() % (u32)(WX - 4)), z = 2 + (int)(rnd() % (u32)(WZ - 4));
        int top = topy[x + WX * z];
        if (top < 2) continue;
        int yb = -1;
        for (int y = 1; y <= top; y++) if (world[IDX(x, y, z)] != AIR) { yb = y; break; }
        if (yb < 1) continue;
        if (u > 0.5f && top - yb < 3 && !(abs(x - VOID_X) < 24 && abs(z - VOID_Z) < 24) && (rnd() % 6) == 0) { /* kucuk kayalar yok olur */
            for (int y = yb; y <= top; y++) { if (!(rnd() & 3)) spawn_particles(x, y, z, world[IDX(x, y, z)]); sb(x, y, z, AIR); budget--; }
            continue;
        }
        for (int i = 0; i < lim; i++) {
            int y = yb + i;
            u8 b = world[IDX(x, y, z)];
            if (b == AIR || b == BEDROCK) break;
            u8 n = eon_pick(x, y, z, 1);
            if (b != n) { sb(x, y, z, n); budget--; }
        }
    }
    /* 2) ustler kararir */
    if (u > 0.3f) {
        int n = (int)((6 + 30 * (u - 0.3f)) * kd), done = 0;
        for (int k = 0; k < n * 3 && done < n; k++) {
            int x = 2 + (int)(rnd() % (u32)(WX - 4)), z = 2 + (int)(rnd() % (u32)(WZ - 4));
            int top = topy[x + WX * z];
            if (top < 2) continue;
            u8 b = world[IDX(x, top, z)];
            if (b == AIR || b == BEDROCK) continue;
            sb(x, top, z, eon_pick(x, top, z, 0));
            done++;
        }
    }
    /* 3) adalar birlesir: yakin adalar arasinda kalinlasan obsidyen boyunlar uzar */
    for (int k = 0; k < eon_nb; k++) {
        float want = u >= 1.0f ? 1.0f : clampf((u - 0.10f - 0.035f * k) / 0.50f, 0, 1), *B = eon_br[k];
        float dx = B[3] - B[0], dy = B[4] - B[1], dz = B[5] - B[2];
        float len = sqrtf(dx * dx + dy * dy + dz * dz) + 0.001f, h = sqrtf(dx * dx + dz * dz) + 0.001f;
        for (int g = 0; g < 4 && eon_brp[k] < want; g++) {
            float t = eon_brp[k], wob = sinf(t * 9.0f + k * 1.7f) * 2.2f;
            int bx = (int)(B[0] + dx * t - dz / h * wob), by = (int)(B[1] + dy * t + sinf(t * 6.0f + k) * 1.2f), bz = (int)(B[2] + dz * t + dx / h * wob);
            eon_blob(bx, by, bz, 2.6f + 1.6f * sinf(t * PI) + (float)(hsh(bx, by, bz) % 100) * 0.008f);
            eon_brp[k] += 1.4f / len;
        }
    }
    /* 4) uzerlerinde obsidyen kuleler yukselir */
    for (int k = 0; k < eon_ns; k++) {
        int want = (int)(eon_sh[k] * clampf((u - 0.35f - 0.02f * k) / 0.40f, 0, 1));
        if (u >= 1.0f) want = eon_sh[k];
        for (int g = 0; g < 2 && eon_spb[k] < want; g++) {
            int h = eon_spb[k]++, y = eon_sp[k][1] + h, sh = eon_sh[k];
            for (int dz = -1; dz <= 1; dz++)
                for (int dx = -1; dx <= 1; dx++) {
                    if (h >= sh * 2 / 3 && (dx || dz)) continue;      /* ust: tek blok */
                    if (h >= sh / 3 && dx && dz) continue;            /* orta: arti seklinde */
                    int x = eon_sp[k][0] + dx, z = eon_sp[k][2] + dz;
                    if (!inb(x, y, z) || world[IDX(x, y, z)] != AIR) continue;
                    sb(x, y, z, h == sh - 1 ? GLOW : ((h % 6) == 5 ? MAGMA : OBSID));
                }
        }
    }
    sb_bg = 0;
}
static void eon_core_pos(float *x, float *y, float *z) { /* cekirdegin yeri: senden cikar, ortaya yukselir, orada asili kalir */
    float fl = eon.phase == 2 ? sm(clampf(eon.t / 2.8f, 0, 1)) : 1.0f;
    *x = eon.fx + (eon.cx - eon.fx) * fl;
    *y = eon.fy + (eon.cy - eon.fy) * fl + sinf(fl * PI) * 3.0f + sinf(gt * 1.3f) * 0.3f * fl;
    *z = eon.fz + (eon.cz - eon.fz) * fl;
}
static void eon_look_at(float x, float y, float z, float rate, float dt) { /* kamera yavasca cekirdege doner */
    float dx = x - pl.x, dy = y - (pl.y + eyeH), dz = z - pl.z, h = sqrtf(dx * dx + dz * dz) + 0.001f;
    float ty = atan2f(-dx, -dz), tp = clampf(atan2f(dy, h), -1.4f, 1.4f), d = ty - yaw, k = clampf(rate * dt, 0, 1);
    while (d > PI) d -= 2 * PI;
    while (d < -PI) d += 2 * PI;
    yaw += d * k; pitch += (tp - pitch) * k;
}
static void eon_expel(void) { /* yillar doldu: cekirdek senden cikar, ortada havada asili kalir ve curumeye baslar */
    int n = count_item(EARTHCORE);
    if (n) remove_item(EARTHCORE, n);
    for (int i = 0; i < MAXITEM; i++) if (items[i].alive && items[i].id == EARTHCORE) items[i].alive = 0; /* yerdeki cekirdek de gider */
    eon.fx = pl.x; eon.fy = pl.y + eyeH - 0.3f; eon.fz = pl.z;
    eon.cx = VOID_X + 0.5f; eon.cy = (float)VOID_Y + 9.0f; eon.cz = VOID_Z + 0.5f;
    eon.phase = 2; eon.t = 0; eon.rot = 0; eon.cd = 0;
    fin.flash = 0.7f; fin.shake = 1.0f;
    snd(SN_BOOM, 1.0f, 0.5f); snd(SN_PORTAL, 1.0f, 0.5f); snd(SN_RUMBLE, 1.0f, 0.45f);
    sayw("CEKIRDEK SENDEN AYRILDI...");
}
static void eon_end_game(void) { /* isin sana carpti: Kara Seytan oldun, oyun bitti */
    devil_form = 1; eon.phase = 0; eon.wait = 0; eon.t = 0;
    state = ST_END; end_t = 0; crackN = 0; shatterT = -1; crackShk = 0;
    hp = 20; flying = 0; msgT = 0;
    mus_tgt = 0; mus_it = 0;
    fin.flash = 0; fin.shake = 0;
    snd(SN_BOOM, 1.0f, 0.4f); snd(SN_ROAR, 1.0f, 0.4f); snd(SN_PORTAL, 1.0f, 0.4f);
}
static void eon_update(float dt) {
    if (cur_dim != 3 || !devil_beaten || dev.on || devil_form) { eon.phase = 0; eon.wait = 0; return; }
    if (eon.phase == 0) {
        if (fin.softland || count_item(EARTHCORE) <= 0) { eon.wait = 0; return; } /* cekirdek cebinde olmali */
        eon.wait += dt;
        if (eon.wait > EON_WAIT_T - 6.0f) fin.shake = fmaxf(fin.shake, 0.12f + 0.06f * (eon.wait - (EON_WAIT_T - 6.0f))); /* sessizlik bozulur */
        if (eon.wait >= EON_WAIT_T) {
            eon.phase = 1; eon.t = 0; eon.year = 0;
            eon_plan();
            fin.flash = 0.6f; fin.shake = 1.0f;
            snd(SN_RUMBLE, 1.0f, 0.4f); snd(SN_ROAR, 0.8f, 0.4f);
            sayw("ZAMAN HIZLANIYOR...");
        }
        return;
    }
    flying = 1; pl.vy = 0; inv_t = 0.2f; /* havada asili kalir, hasar almaz (kirmizi parlama yok) */
    float cx, cy, cz;
    if (eon.phase == 1) { /* yillar akar */
        eon.t += dt;
        float u = clampf(eon.t / EON_WARP_T, 0, 1);
        eon.year = EON_YEARS * u * u * u; /* once yavas, sonra giderek hizlanir */
        fin.shake = fmaxf(fin.shake, 0.12f + 0.35f * u);
        if ((int)(eon.t / 1.1f) != (int)((eon.t - dt) / 1.1f)) snd(SN_RUMBLE, 0.8f, 0.5f + 0.9f * u);
        eon_morph(dt, u, 1.0f);
        if (eon.t >= EON_WARP_T) { eon.year = EON_YEARS; eon_expel(); }
        return;
    }
    eon_core_pos(&cx, &cy, &cz);
    if (eon.phase == 2) { /* cekirdek ortada curur */
        eon.t += dt;
        eon.rot = clampf(eon.t / EON_ROT_T, 0, 1);
        eon.year = EON_YEARS * (1.0f + 5.0f * eon.rot * eon.rot); /* yillar akmaya devam eder */
        eon_morph(dt, 1.0f, 0.5f);
        if (eon.t < 3.5f) eon_look_at(cx, cy, cz, 1.6f, dt);
        fin.shake = fmaxf(fin.shake, 0.05f + 0.15f * eon.rot);
        eon.cd -= dt;
        if (eon.cd <= 0 && eon.t > 2.0f) { /* curuyen parcalar dokulur */
            eon.cd = 0.45f - 0.3f * eon.rot;
            spawn_particles((int)floorf(cx), (int)floorf(cy), (int)floorf(cz), eon.rot < 0.35f ? LEAVES : ((rnd() & 1) ? DIRT : GRAVEL));
        }
        if ((int)(eon.t / 2.0f) != (int)((eon.t - dt) / 2.0f)) snd(SN_RUMBLE, 0.5f, 0.45f + 0.2f * eon.rot);
        if (eon.rot >= 1.0f) { eon.phase = 3; eon.t = 0; snd(SN_ROAR, 0.8f, 0.5f); sayw("CEKIRDEK KURUDU..."); }
        return;
    }
    if (eon.phase == 3) { /* kuruyan cekirdek isin icin sarj olur */
        eon.t += dt;
        float c = clampf(eon.t / EON_CHARGE_T, 0, 1);
        eon_look_at(cx, cy, cz, 2.5f, dt);
        fin.shake = fmaxf(fin.shake, 0.15f + 0.5f * c);
        if ((int)(eon.t / 0.5f) != (int)((eon.t - dt) / 0.5f)) snd(SN_RUMBLE, 0.7f, 0.7f + 0.8f * c);
        if (eon.t >= EON_CHARGE_T) { eon.phase = 4; eon.t = 0; fin.flash = 0.8f; snd(SN_BOOM, 1.0f, 0.6f); snd(SN_ROAR, 1.0f, 0.7f); }
        return;
    }
    if (eon.phase == 4) { /* isin sana ulasir ve carpar */
        eon.t += dt;
        eon_look_at(cx, cy, cz, 3.0f, dt);
        fin.shake = 1.0f;
        float k = clampf((eon.t - 0.55f * EON_BEAM_T) / (0.45f * EON_BEAM_T), 0, 1);
        if (k > 0) fin.flash = fmaxf(fin.flash, k);
        if (eon.t >= EON_BEAM_T) eon_end_game();
    }
}

static void reborn_world(void) { /* DUNYA CEKIRDEGI karanlik dunya portalina atildi: portal patlar, karanlik dunya yok olur, yerine aydinlik dunya gelir */
    /* yeryuzu OLDUGU GIBI kalir; portal ayni yerde durur. Yalnizca worlds[1] (karanlik dunya / VOID) aydinlik dunya ile degisir. */
    boss.on = 0; boss.dead = 0; devil_form = 0; eon.phase = 0;
    memset(&dev, 0, sizeof(dev)); fin.stage = 0; fin.t = 0; fin.fallT = 0; fin.softland = 0; fin.cd = 0;
    for (int i = 0; i < MAXCHEST; i++) if (chests[i].used && chests[i].dim == 1) chests[i].used = 0; /* karanlik dunyanin sandiklari da gider */
    gen_light();
    reborn = 1;
    gold_pop = GOLD_POP_T;
    for (int i = 0; i < 70; i++) spawn_particles(cave.x - 2 + rnd() % 5, cave.y + rnd() % 6, cave.z - 3 + rnd() % 8, (rnd() & 1) ? GOLDB : GLOW); /* patlama kivilcimlari */
    fin.flash = 1.0f; fin.shake = 1.0f;
    mus_tgt = 0; mus_it = 0;
    snd(SN_BOOM, 1.0f, 0.6f); snd(SN_BOOM, 1.0f, 1.0f); snd(SN_PORTAL, 1.0f, 1.6f); snd(SN_RUMBLE, 1.0f, 0.5f);
    sayw("PORTAL PATLADI: AYDINLIK DUNYA DOGDU!");
}
static void gold_start(void) { /* DUNYA CEKIRDEGI karanlik dunya portalina atildi: portal sararmaya baslar */
    gold_on = 1; gold_t = 0;
    fin.shake = fmaxf(fin.shake, 0.3f);
    snd(SN_PORTAL, 1.0f, 1.9f); snd(SN_CHARGE, 0.9f, 1.0f); snd(SN_RUMBLE, 0.8f, 0.7f);
    sayw("PORTAL SARARIYOR...");
}
static void finale_update(float dt) {
    if (fin.flash > 0) fin.flash -= dt * 0.8f;
    if (fin.cd > 0 && fin.cd < 90.0f) fin.cd -= dt;
    if (fin.glitch > 0) fin.glitch -= dt;
    fin.shake = fmaxf(0, fin.shake - dt * 0.8f);
    if (gold_pop > 0) { /* patlama efekti: portal agzindan sari kivilcimlar saclir */
        float before = gold_pop;
        gold_pop -= dt;
        if (!cur_dim && !mtn && cave.on && (int)(gold_pop / 0.06f) != (int)(before / 0.06f)) {
            spawn_particles(cave.x - 1 + rnd() % 3, cave.y + rnd() % 5, cave.z + 1 + rnd() % 3, (rnd() & 1) ? GOLDB : GLOW);
            spawn_particles(cave.x - 3 + rnd() % 7, cave.y + rnd() % 3, cave.z + 2 + rnd() % 5, GOLDB);
        }
        if (gold_pop < 0) gold_pop = 0;
    }
    if (gold_on) { /* portal sararir, titresim artar; sure dolunca aydinlik dunya dogar */
        gold_t += dt;
        float gk = clampf(gold_t / GOLD_T, 0, 1);
        fin.shake = fmaxf(fin.shake, 0.12f + 0.4f * gk);
        if (cave.on && !mtn && (int)(gold_t / 0.35f) != (int)((gold_t - dt) / 0.35f))
            spawn_particles(cave.x - 1 + rnd() % 3, cave.y + rnd() % 5, cave.z - 2, GOLDB);
        if ((int)(gold_t / 1.1f) != (int)((gold_t - dt) / 1.1f)) snd(SN_RUMBLE, 0.7f, 0.6f + 0.8f * gk);
        if (gold_t >= GOLD_T) { gold_on = 0; gold_t = 0; reborn_world(); return; }
    }
    int in_dark = cur_dim == 1 && boss.on && boss.dead && !void_done;
    if (in_dark && fin.stage == 1) { /* bozuk portal: ara sira titrer ve parazit yapar */
        fin.rumbleT -= dt;
        if (fin.rumbleT <= 0) {
            fin.rumbleT = 1.2f + rndf() * 2.0f; fin.shake = fmaxf(fin.shake, 0.35f + rndf() * 0.3f); fin.glitch = 0.25f + rndf() * 0.3f;
            snd(SN_RUMBLE, 0.45f, 1.2f + rndf() * 0.6f);
        }
    }
    if (in_dark && fin.stage == 2) { /* dunya yavas yavas yok olur */
        fin.t += dt; flying = 0;
        fin.shake = fmaxf(fin.shake, fin.t < 1.2f ? 1.0f : 0.55f);
        fin.rumbleT -= dt;
        if (fin.rumbleT <= 0) { fin.rumbleT = 2.4f; snd(SN_RUMBLE, 1.0f, 0.6f + rndf() * 0.2f); }
        float spd = clampf(fin.rmax / 20.0f, 6.0f, 11.0f);          /* ~20 sn'de tum dunya biter: kosarak kacilamaz */
        float R = fin.rmax - (fin.t - 1.2f) * spd;                  /* kenarlardan merkeze: kalan zemin yaricapi kuculur */
        if (R < -1.0f) R = -1.0f;
        if (fin.ringR - R >= 2.0f || (R <= -1.0f && fin.ringR > -1.0f)) { fin_collapse_in(R, fin.ringR); fin.ringR = R; }
        if (!fin.told && fin.ringR < 40.0f) { fin.told = 1; say("KACACAK YER KALMADI..."); snd(SN_ROAR, 0.8f, 0.5f); }
        if (fin.fallT > 0 || pl.y < 0.5f) fin.fallT += dt; /* dibe dustu: 2 sn sonra isinlan */
        if (fin.fallT >= 2.0f || fin.t > fin.rmax / spd + 14.0f) enter_void();
    }
    if (cur_dim == 3) {
        void_t += dt;
        if (fin.softland && pl.ground) { fin.softland = 0; void_land(); }
        if (!devil_beaten && !dev.told && void_t > 3.0f) { dev.told = 1; say("BIR SEY YAKLASIYOR..."); snd(SN_RUMBLE, 1.0f, 0.5f); }
        if (!devil_beaten && !dev.started && void_t > 8.0f) devil_start(0);
        devil_update(dt);
        eon_update(dt);
        /* gerilim muzigi: "bir sey yaklasiyor" ile baslar, eller yukselirken artar, savasta en yuksek */
        float mt = 0, mi = 0;
        if (dev.on && !dev.dead) {
            mt = 1.0f;
            if (dev.t < DEVIL_HEAD_T) mi = 0.30f + 0.30f * clampf(dev.t / DEVIL_HANDS_T, 0, 1);
            else mi = 0.60f + 0.25f * dev.rise;
            if (dev.atk == 1 || dev.atk == 2 || dev.hs == HS_CHARGE || dev.hs == HS_FLY) mi += 0.12f;
            if (dev.phase2) mi += 0.10f;
        } else if (!dev.on && void_t > 2.0f) { mt = 0.55f; mi = 0.12f; }
        mus_tgt = mt; mus_it = clampf(mi, 0, 1);
    } else { mus_tgt = 0; mus_it = 0; }
}
static void update_fire(float dt) {
    for (int i = 0; i < MAXFIRE; i++) {
        Fire *f = &fires[i];
        if (!f->on) continue;
        if (gb(f->x, f->y, f->z) != FIRE) { f->on = 0; continue; }
        f->life -= dt; f->tick -= dt;
        if (f->tick <= 0) {
            f->tick = 0.4f;
            float cx = f->x + .5f, cz = f->z + .5f;
            if (fabsf(pl.x - cx) < 0.8f && fabsf(pl.z - cz) < 0.8f && pl.y < f->y + 1 && pl.y + 1.8f > f->y) hurt(1.5f);
            for (int m = 0; m < MAXMOB; m++)
                if (mobs[m].alive && fabsf(mobs[m].e.x - cx) < 0.8f && fabsf(mobs[m].e.z - cz) < 0.8f && mobs[m].e.y < f->y + 1 && mobs[m].e.y + 1.5f > f->y) {
                    mobs[m].hp -= 3; mobs[m].hurt = 0.3f;
                    if (mobs[m].hp <= 0) mobs[m].alive = 0;
                }
            int fuel = 0, wet = 0;
            for (int d = 0; d < 6; d++) {
                int nx = f->x + FN[d][0], ny = f->y + FN[d][1], nz = f->z + FN[d][2];
                u8 nb = gb(nx, ny, nz);
                if (is_water(nb)) wet = 1;
                else if (nb == TNT) prime_tnt(nx, ny, nz, 1.0f + rndf());
                else if (flammable(nb)) { fuel = 1; if (rndf() < 0.35f) set_fire(nx, ny, nz); }
            }
            if (fuel && f->life < 1.5f) f->life = 1.5f;
            if (wet) f->life = 0;
        }
        if (f->life <= 0) { sb(f->x, f->y, f->z, AIR); f->on = 0; }
    }
}
static void update_ptnt(float dt) {
    for (int i = 0; i < MAXPTNT; i++) {
        PTnt *p = &ptnts[i];
        if (!p->on) continue;
        p->e.vy -= 25 * dt;
        phys_move(&p->e, 0.4f, 0.9f, dt);
        if (p->e.ground) { p->e.vx *= 0.8f; p->e.vz *= 0.8f; }
        p->fuse -= dt;
        if (p->e.y < -10) { p->on = 0; continue; }
        if (p->fuse <= 0) { p->on = 0; explode((int)floorf(p->e.x), (int)floorf(p->e.y + 0.5f), (int)floorf(p->e.z), 4, 0); }
    }
}
static void update_particles(float dt) {
    for (int i = 0; i < MAXPART; i++) {
        Part *p = &parts[i];
        if (!p->on) continue;
        p->life -= dt;
        if (p->life <= 0) { p->on = 0; continue; }
        p->vy -= 18 * dt;
        p->x += p->vx * dt; p->y += p->vy * dt; p->z += p->vz * dt;
        if (solid_b(gb((int)floorf(p->x), (int)floorf(p->y - 0.05f), (int)floorf(p->z)))) { p->vy = 0; p->vx *= 0.6f; p->vz *= 0.6f; }
    }
}
static void update_items(float dt) {
    for (int i = 0; i < MAXITEM; i++) {
        Item *it = &items[i];
        if (!it->alive) continue;
        it->age += dt;
        if (it->age > 300) { it->alive = 0; continue; }
        if (in_lava(it->e.x, it->e.y + 0.1f, it->e.z)) { it->alive = 0; continue; } /* esya lavda yanar */
        if (in_water(it->e.x, it->e.y + 0.1f, it->e.z)) { /* suda yuzer ve akintiyla gider */
            float flx, flz, k = clampf(4 * dt, 0, 1);
            water_flow(it->e.x, it->e.y + 0.1f, it->e.z, &flx, &flz);
            it->e.vx += (flx * 1.4f - it->e.vx) * k; it->e.vz += (flz * 1.4f - it->e.vz) * k;
            it->e.vy += (0.7f - it->e.vy) * k;
        } else {
            it->e.vy -= 20 * dt;
            if (it->e.ground) { float f = on_ice(&it->e) ? 0.98f : 0.8f; it->e.vx *= f; it->e.vz *= f; }
        }
        phys_move(&it->e, 0.15f, 0.3f, dt);
        if (it->e.y < -10) { it->alive = 0; continue; }
        if (cave.on && !cur_dim && !mtn && !cave.state && it->id == KEYCORE && it->e.ground &&
            fabsf(it->e.x - (cave.x + .5f)) < 1.4f && fabsf(it->e.z - (cave.z + 4.5f)) < 1.4f && fabsf(it->e.y - cave.y) < 1.2f) {
            if (--it->n == 0) it->alive = 0; /* yere atilan anahtar cekirdegi de muhru cozer */
            gate_start();
            continue;
        }
        if (it->id == KEYCORE && cur_dim == 1 && boss.on && boss.dead && fin.stage < 2 && fin.cd <= 0) { /* cekirdek arena portalina atildi */
            float px = it->e.x - (boss.cx + .5f), pz = it->e.z - (boss.cz + .5f);
            if (fabsf(px) < 2.6f && fabsf(pz) < 2.4f && it->e.y > boss.cy - 0.6f && it->e.y < boss.cy + 5.0f) {
                if (--it->n <= 0) it->alive = 0;
                finale_core();
                continue;
            }
        }
        if (it->id == EARTHCORE && !cur_dim && !mtn && !reborn && !gold_on && cave.on && cave.state == 2) { /* Kara Seytan yenilmemis olsa bile calisir */ /* yeryuzundeki KARANLIK DUNYA PORTALINA (kapinin icine) atildi */
            float px = it->e.x - (cave.x + .5f), pz = it->e.z - cave.z;
            if (fabsf(px) < 2.0f && pz < -1.0f && pz > -4.0f && it->e.y > cave.y - 1.0f && it->e.y < cave.y + 5.0f) {
                if (--it->n <= 0) it->alive = 0;
                gold_start(); /* portal sararir; aydinlik dunya GOLD_T sn sonra finale_update'te dogar */
                continue;
            }
        }
        if (it->age > it->delay) {
            float dx = pl.x - it->e.x, dy = pl.y + 0.8f - it->e.y, dz = pl.z - it->e.z;
            if (dx * dx + dy * dy + dz * dz < 2.0f) {
                add_d = it->d;
                int left = add_item(it->id, it->n);
                if (left < it->n) snd(SN_PICK, 0.55f, 0.9f + rndf() * 0.35f);
                it->n = left;
                if (!left) it->alive = 0;
            }
        }
    }
}

static void update_time(float dt) {
    if (LIGHTW) { dayf = 1.0f; return; } /* aydinlik dunya: hep gunduz (yeryuzunun saati bu sirada durur) */
    if (timeMode == 0) dayT += dt / 600.0f;
    else dayT = timeMode == 1 ? 0.25f : 0.75f;
    if (dayT >= 1) dayT -= 1;
    dayf = (cur_dim && cur_dim != 4) ? 0 : clampf(sinf(dayT * 2 * PI) * 2.0f + 0.4f, 0, 1);
}
static float wtick, gtick;
static void sim_update(float dt) {
    gtick += dt;
    if (gtick >= 0.08f) { gtick = 0; q_run(&gq, grav_check, 96); }
    wtick += dt;
    if (wtick >= 0.22f) { wtick = 0; q_run(&wq, water_update, 320); }
    update_fall(dt);
    farm_tick();
}

/* ---------------- 3D cizim ---------------- */
static const int BQ[6][4] = {{1,3,7,5},{4,6,2,0},{2,3,7,6},{0,1,5,4},{4,5,7,6},{0,1,3,2}};
static const float BSH[6] = {0.78f, 0.78f, 1.0f, 0.5f, 0.88f, 0.88f};
static int box_id, box_tile = -1, box_alpha = 255;
/* kose toplayici: ayni durumdaki kucuk parcalar tek cizim komutunda gider */
#define BATCH 720
static V3 *bat;
static int batn, baton;
static void bat_flush(void) {
    if (batn) sceGumDrawArray(GU_TRIANGLES, VT3, batn, 0, bat);
    bat = NULL; batn = 0;
}
static V3 *vbuf(int n) {
    if (!baton) return sceGuGetMemory(n * sizeof(V3));
    if (batn + n > BATCH) bat_flush();
    if (!bat) bat = sceGuGetMemory(BATCH * sizeof(V3));
    batn += n;
    return bat + batn - n;
}
static void vdraw(const V3 *v, int n) {
    if (!baton) sceGumDrawArray(GU_TRIANGLES, VT3, n, 0, v);
}
static void box(float cx, float cy, float cz, float hx, float hy, float hz, float yw, int r, int g, int b) {
    V3 *v = vbuf(36);
    float s = 0, c = 1, px[8], py[8], pz[8];
    if (yw != 0) { s = sinf(yw); c = cosf(yw); }
    for (int i = 0; i < 8; i++) {
        float lx = (i & 1) ? hx : -hx, ly = (i & 2) ? hy : -hy, lz = (i & 4) ? hz : -hz;
        px[i] = cx + lx * c + lz * s; py[i] = cy + ly; pz[i] = cz - lx * s + lz * c;
    }
    static const int T[6] = {0, 1, 2, 0, 2, 3};
    int k = 0;
    if (DARKDIM) { r = (int)(r * (DIM_R + 0.12f)); g = (int)(g * (DIM_G + 0.12f)); b = (int)(b * (DIM_B + 0.15f)); }
    for (int f = 0; f < 6; f++) {
        u8 col[3] = {(u8)r, (u8)g, (u8)b};
        u32 cc = mk(col, BSH[f], box_alpha);
        int tile = box_tile >= 0 ? box_tile : (box_id > 0 ? TILE[box_id][f == 2 ? 0 : (f == 3 ? 2 : 1)] : -1);
        for (int t = 0; t < 6; t++) {
            int i = BQ[f][T[t]];
            v[k].u = v[k].v = 0;
            if (tile >= 0) { int lp[3] = {i & 1, (i >> 1) & 1, (i >> 2) & 1}; face_uvp(f, lp, tile, &v[k].u, &v[k].v); }
            v[k].c = cc; v[k].x = px[i]; v[k].y = py[i]; v[k].z = pz[i]; k++;
        }
    }
    vdraw(v, 36);
}
/* ---- kamera ve gorus piramidi ---- */
static struct { float ex, ey, ez, f[3], r[3], u[3], th, tv, kh, kv, far, pl[4][3]; } cam;
static void cam_update(float fovy, float far_) {
    cam.ex = pl.x; cam.ey = pl.y + eyeH; cam.ez = pl.z;
    look_dir(&cam.f[0], &cam.f[1], &cam.f[2]);
    cam.r[0] = cosf(yaw); cam.r[1] = 0; cam.r[2] = -sinf(yaw);
    cam.u[0] = cam.r[1] * cam.f[2] - cam.r[2] * cam.f[1];
    cam.u[1] = cam.r[2] * cam.f[0] - cam.r[0] * cam.f[2];
    cam.u[2] = cam.r[0] * cam.f[1] - cam.r[1] * cam.f[0];
    cam.tv = tanf(fovy * 0.5f * PI / 180.0f);
    cam.th = cam.tv * 16.0f / 9.0f;
    cam.kh = sqrtf(1 + cam.th * cam.th);
    cam.kv = sqrtf(1 + cam.tv * cam.tv);
    cam.far = far_;
    for (int i = 0; i < 3; i++) { /* sol, sag, alt, ust duzlem normalleri (iceri dogru) */
        cam.pl[0][i] = cam.f[i] * cam.th + cam.r[i];
        cam.pl[1][i] = cam.f[i] * cam.th - cam.r[i];
        cam.pl[2][i] = cam.f[i] * cam.tv + cam.u[i];
        cam.pl[3][i] = cam.f[i] * cam.tv - cam.u[i];
    }
}
/* eksen hizali kutu gorus piramidine degiyor mu: kureden cok daha siki, bosuna bolum yuklenmez */
static int box_in_view(float x0, float y0, float z0, float s) {
    float lo[3] = {x0 - cam.ex, y0 - cam.ey, z0 - cam.ez};
    for (int p = 0; p < 4; p++) {
        float d = 0;
        for (int i = 0; i < 3; i++) d += cam.pl[p][i] * (cam.pl[p][i] > 0 ? lo[i] + s : lo[i]);
        if (d < 0) return 0;
    }
    float mn = 0, mx = 0;
    for (int i = 0; i < 3; i++) {
        mn += cam.f[i] * (cam.f[i] > 0 ? lo[i] : lo[i] + s);
        mx += cam.f[i] * (cam.f[i] > 0 ? lo[i] + s : lo[i]);
    }
    return mx >= 0 && mn <= cam.far;
}
/* (x,y,z) merkezli R yaricapli kure ekranda gorunebilir mi */
static int in_view(float x, float y, float z, float R) {
    float dx = x - cam.ex, dy = y - cam.ey, dz = z - cam.ez;
    float d = dx * cam.f[0] + dy * cam.f[1] + dz * cam.f[2];
    if (d < -R || d > cam.far + R) return 0;
    float h = dx * cam.r[0] + dz * cam.r[2];
    if (fabsf(h) > d * cam.th + R * cam.kh) return 0;
    float v = dx * cam.u[0] + dy * cam.u[1] + dz * cam.u[2];
    return fabsf(v) <= d * cam.tv + R * cam.kv;
}

/* mob govde parcasi: lx = saga, ly = yukari, lz = ileri; part_k tum modeli buyutur */
static float part_k = 1.0f;
static void part(const Mob *m, float lx, float ly, float lz, float hx, float hy, float hz, int r, int g, int b) {
    float w = m->yaw, fx = -sinf(w), fz = -cosf(w), rx = cosf(w), rz = -sinf(w), k = part_k;
    if (m->hurt > 0) { r = 255; g /= 3; b /= 3; }
    lx *= k; ly *= k; lz *= k;
    box(m->e.x + rx * lx + fx * lz, m->e.y + ly, m->e.z + rz * lx + fz * lz, hx * k, hy * k, hz * k, w, r, g, b);
}
/* SHEERHA (patlayici mob): mavi, tekerlekli kaplumbaga - iskelet kafa, kemik rengi seytan kulaklari, sirtinda kahverengi daire */
static void bwheel(const Mob *m, float x, float z, float ang) {
    const float cy = 0.22f; /* tekerlek merkezi: govde icinde kalan aksla ayni yukseklik */
    float s = x > 0 ? 1.0f : -1.0f, ox = 0.05f * sinf(ang), oz = 0.05f * cosf(ang);
    part(m, x, cy, z, 0.06f, 0.15f, 0.065f, 28, 28, 34);                           /* lastik: sekiz kose */
    part(m, x, cy, z, 0.06f, 0.065f, 0.15f, 28, 28, 34);
    part(m, x, cy, z, 0.06f, 0.108f, 0.108f, 28, 28, 34);
    part(m, x + s * 0.05f, cy, z, 0.015f, 0.075f, 0.075f, 150, 150, 160);           /* jant */
    part(m, x + s * 0.065f, cy + ox, z + oz, 0.012f, 0.025f, 0.025f, 240, 240, 245); /* donen kol */
    part(m, x + s * 0.065f, cy - ox, z - oz, 0.012f, 0.025f, 0.025f, 240, 240, 245);
}
static void draw_sheerha(const Mob *m, float sw) {
    float fuse = clampf(m->atk / 1.5f, 0, 1);
    int flash = fuse > 0 && (((int)(gt * (8 + fuse * 14))) & 1);
    float pulse = 0.5f + 0.5f * sinf(gt * (4 + fuse * 20));
    float ang = m->anim * 1.3f;
    int b1r = flash ? 255 : 36,  b1g = flash ? 245 : 104, b1b = flash ? 235 : 225;  /* kabuk alt */
    int b2r = flash ? 255 : 52,  b2g = flash ? 250 : 128, b2b = flash ? 240 : 240;  /* kabuk orta */
    int b3r = flash ? 255 : 74,  b3g = flash ? 250 : 156, b3b = flash ? 245 : 255;  /* kabuk ust */
    const int BR = 238, BG = 233, BB = 216;                                          /* kemik rengi */
    (void)sw;
    part_k = 1.0f + fuse * 0.28f;

    /* sasi govdenin iki yanindan tekerlere kadar uzanir: tekerler govdeye bitisik */
    part(m, 0, 0.29f, 0, 0.34f, 0.09f, 0.42f, 22, 62, 150);
    for (int s = -1; s <= 1; s += 2)
        for (int k = -1; k <= 1; k += 2) bwheel(m, s * 0.37f, k * 0.28f, ang);
    part(m, 0, 0.22f, 0.28f, 0.37f, 0.02f, 0.02f, 70, 70, 78);                     /* akslar govdenin icinden gecer */
    part(m, 0, 0.22f, -0.28f, 0.37f, 0.02f, 0.02f, 70, 70, 78);

    /* mavi kabuk: ust uste uc kat */
    part(m, 0, 0.42f, -0.04f, 0.33f, 0.08f, 0.40f, b1r, b1g, b1b);
    part(m, 0, 0.53f, -0.04f, 0.27f, 0.05f, 0.33f, b2r, b2g, b2b);
    part(m, 0, 0.60f, -0.04f, 0.19f, 0.03f, 0.24f, b3r, b3g, b3b);
    part(m, 0, 0.485f, 0.37f, 0.30f, 0.012f, 0.012f, 20, 55, 130);                  /* on kenar cizgisi */

    /* sirtin ortasinda kahverengi daire */
    part(m, 0, 0.635f, -0.04f, 0.13f, 0.010f, 0.07f, 140, 88, 44);
    part(m, 0, 0.635f, -0.04f, 0.07f, 0.010f, 0.13f, 140, 88, 44);
    part(m, 0, 0.635f, -0.04f, 0.10f, 0.010f, 0.10f, 140, 88, 44);
    part(m, 0, 0.640f, -0.04f, 0.05f, 0.010f, 0.05f, 104, 62, 28);

    part(m, 0, 0.34f, -0.47f, 0.04f, 0.04f, 0.06f, 36, 104, 225);                   /* kuyruk */

    /* iskelet kafa */
    part(m, 0, 0.40f, 0.40f, 0.08f, 0.07f, 0.08f, BR - 10, BG - 11, BB - 12);       /* boyun */
    part(m, 0, 0.54f, 0.52f, 0.17f, 0.11f, 0.15f, BR, BG, BB);                      /* kafatasi */
    part(m, 0, 0.67f, 0.51f, 0.14f, 0.03f, 0.13f, BR, BG, BB);                      /* ust kubbe */
    part(m, 0, 0.285f, 0.54f, 0.125f, 0.045f, 0.12f, BR - 8, BG - 9, BB - 10);      /* alt cene: asagi acik */
    for (int s = -1; s <= 1; s += 2) {
        part(m, s * 0.125f, 0.38f, 0.58f, 0.015f, 0.05f, 0.09f, BR - 8, BG - 9, BB - 10); /* cene mafsali */
        part(m, s * 0.15f, 0.47f, 0.655f, 0.035f, 0.035f, 0.03f, BR, BG, BB);       /* elmacik kemikleri */
        part(m, s * 0.09f, 0.565f, 0.672f, 0.058f, 0.06f, 0.008f, 14, 10, 12);      /* goz yuvalari */
        part(m, s * 0.09f, 0.565f, 0.679f, 0.032f, 0.032f, 0.006f, 255, 190 + (int)(60 * pulse), 20); /* sari gozler */
        part(m, s * 0.115f, 0.640f, 0.676f, 0.04f, 0.014f, 0.008f, BR - 52, BG - 52, BB - 50); /* kaslar */
        part(m, s * 0.063f, 0.626f, 0.676f, 0.03f, 0.014f, 0.008f, BR - 52, BG - 52, BB - 50);
    }
    part(m, 0, 0.490f, 0.672f, 0.013f, 0.014f, 0.008f, 24, 20, 20);                 /* burun: ters kalp */
    part(m, -0.017f, 0.463f, 0.672f, 0.012f, 0.026f, 0.008f, 24, 20, 20);
    part(m, 0.017f, 0.463f, 0.672f, 0.012f, 0.026f, 0.008f, 24, 20, 20);
    part(m, 0, 0.375f, 0.664f, 0.11f, 0.047f, 0.006f, 30, 24, 24);                  /* acik agizin ici */
    for (int g = -2; g <= 2; g++) part(m, g * 0.04f, 0.408f, 0.670f, 0.009f, 0.016f, 0.006f, 250, 247, 235);       /* ust disler (kucuk) */
    for (int g = -1; g <= 2; g++) part(m, g * 0.04f - 0.02f, 0.348f, 0.670f, 0.009f, 0.016f, 0.006f, 244, 240, 226); /* alt disler (kucuk) */

    /* seytan kulaklari: yana ve yukari sivrilir, iskeletle ayni renk */
    for (int s = -1; s <= 1; s += 2) {
        part(m, s * 0.205f, 0.61f, 0.50f, 0.035f, 0.035f, 0.03f, BR, BG, BB);
        part(m, s * 0.235f, 0.665f, 0.50f, 0.028f, 0.035f, 0.025f, BR, BG, BB);
        part(m, s * 0.255f, 0.72f, 0.50f, 0.018f, 0.035f, 0.018f, BR, BG, BB);
    }
    part_k = 1.0f;
}
static void draw_sheep(const Mob *m, float sw) {
    int shorn = m->shorn > 0;
    for (int s = -1; s <= 1; s += 2)
        for (int k = -1; k <= 1; k += 2) {
            float st = sw * 0.14f * s * k;
            part(m, s * 0.19f, 0.22f, k * 0.28f + st, 0.075f, 0.22f, 0.075f, 66, 56, 52);
            if (!shorn) part(m, s * 0.19f, 0.40f, k * 0.28f + st * 0.5f, 0.105f, 0.08f, 0.105f, 226, 224, 214);
        }
    if (shorn) part(m, 0, 0.64f, 0, 0.25f, 0.21f, 0.43f, 218, 178, 164);
    else { /* kabarik yun */
        part(m, 0, 0.70f, -0.02f, 0.36f, 0.27f, 0.47f, 236, 234, 226);
        part(m, 0, 0.99f, -0.06f, 0.27f, 0.05f, 0.35f, 248, 247, 240);
        part(m, 0, 0.71f, -0.04f, 0.42f, 0.18f, 0.34f, 226, 224, 214);
        part(m, 0, 0.74f, -0.51f, 0.22f, 0.17f, 0.07f, 244, 243, 236);
    }
    part(m, 0, 0.87f, 0.55f, 0.17f, 0.18f, 0.17f, 82, 68, 62);                       /* bas */
    if (!shorn) part(m, 0, 1.07f, 0.52f, 0.19f, 0.07f, 0.15f, 246, 245, 238);
    part(m, 0, 0.78f, 0.735f, 0.10f, 0.075f, 0.025f, 110, 90, 84);                   /* burun */
    for (int s = -1; s <= 1; s += 2) {
        part(m, s * 0.235f, 0.93f, 0.52f, 0.075f, 0.035f, 0.05f, 82, 68, 62);        /* kulaklar */
        part(m, s * 0.09f, 0.93f, 0.728f, 0.04f, 0.035f, 0.008f, 245, 245, 245);     /* gozler */
        part(m, s * 0.09f, 0.93f, 0.740f, 0.018f, 0.025f, 0.006f, 15, 15, 20);
    }
}
/* kecim: beyaz tuylu, boynuzlu, sakalli dag kecisi */
static void draw_goat(const Mob *m, float sw) {
    for (int s = -1; s <= 1; s += 2)
        for (int k = -1; k <= 1; k += 2) {
            float st = sw * 0.14f * s * k;
            part(m, s * 0.17f, 0.27f, k * 0.29f + st, 0.055f, 0.27f, 0.055f, 214, 208, 198);   /* bacak */
            part(m, s * 0.17f, 0.03f, k * 0.29f + st, 0.07f, 0.03f, 0.07f, 70, 62, 58);        /* tirnak */
        }
    part(m, 0, 0.66f, 0, 0.20f, 0.19f, 0.40f, 234, 230, 220);                                   /* govde */
    part(m, 0, 0.84f, -0.02f, 0.19f, 0.035f, 0.37f, 208, 200, 186);                             /* sirt tuyu */
    part(m, 0, 0.62f, -0.02f, 0.215f, 0.13f, 0.34f, 224, 218, 206);                             /* yan tuyler */
    part(m, 0, 0.88f, 0.36f, 0.10f, 0.18f, 0.10f, 232, 227, 217);                               /* boyun */
    part(m, 0, 1.03f, 0.49f, 0.13f, 0.14f, 0.16f, 238, 233, 223);                               /* bas */
    part(m, 0, 0.94f, 0.65f, 0.085f, 0.075f, 0.075f, 206, 196, 184);                            /* burun */
    part(m, 0, 0.78f, 0.60f, 0.03f, 0.10f, 0.025f, 196, 188, 176);                              /* sakal */
    part(m, 0, 0.80f, -0.43f, 0.04f, 0.07f, 0.03f, 226, 220, 208);                              /* kuyruk */
    for (int s = -1; s <= 1; s += 2) {
        part(m, s * 0.07f, 1.22f, 0.45f, 0.032f, 0.12f, 0.032f, 120, 100, 80);                  /* boynuz */
        part(m, s * 0.07f, 1.36f, 0.39f, 0.032f, 0.05f, 0.05f, 96, 78, 60);                     /* boynuz ucu (geriye kivrik) */
        part(m, s * 0.18f, 1.05f, 0.47f, 0.07f, 0.025f, 0.04f, 224, 216, 204);                  /* kulak */
        part(m, s * 0.08f, 1.06f, 0.652f, 0.025f, 0.025f, 0.01f, 232, 212, 88);                 /* goz */
        part(m, s * 0.08f, 1.06f, 0.663f, 0.01f, 0.025f, 0.006f, 15, 15, 20);
    }
}
/* domuz: koyunla ayni detay seviyesi - katmanli govde, tirnakli bacaklar, diskli burun, kulaklar, kivrik kuyruk */
static void draw_pig(const Mob *m, float sw) {
    const int BR = 236, BG = 148, BB = 160;   /* govde */
    const int LR = 247, LG = 174, LB = 182;   /* acik ton */
    const int MR = 224, MG = 136, MB = 150;   /* orta ton */
    const int DR = 206, DG = 114, DB = 128;   /* koyu ton */
    for (int s = -1; s <= 1; s += 2)
        for (int k = -1; k <= 1; k += 2) {
            float st = sw * 0.14f * s * k;
            part(m, s * 0.20f, 0.19f, k * 0.31f + st, 0.10f, 0.17f, 0.10f, MR, MG, MB);          /* bacak */
            part(m, s * 0.20f, 0.035f, k * 0.31f + st, 0.108f, 0.035f, 0.108f, 86, 58, 62);      /* tirnak */
        }
    part(m, 0, 0.53f, 0, 0.34f, 0.20f, 0.50f, BR, BG, BB);                                       /* govde */
    part(m, 0, 0.70f, -0.02f, 0.29f, 0.04f, 0.45f, LR, LG, LB);                                  /* sirt ustu */
    part(m, 0, 0.335f, 0, 0.29f, 0.03f, 0.45f, LR, LG, LB);                                      /* karin */
    part(m, 0, 0.55f, -0.515f, 0.30f, 0.17f, 0.015f, MR, MG, MB);                                /* kalca arka */
    for (int s = -1; s <= 1; s += 2) {
        part(m, s * 0.352f, 0.52f, -0.30f, 0.014f, 0.15f, 0.17f, MR, MG, MB);                    /* but */
        part(m, s * 0.352f, 0.54f, 0.30f, 0.014f, 0.14f, 0.15f, MR, MG, MB);                     /* omuz */
        part(m, s * 0.356f, 0.62f, -0.12f, 0.012f, 0.06f, 0.09f, DR, DG, DB);                    /* yan leke */
    }
    part(m, 0, 0.60f, -0.56f, 0.022f, 0.022f, 0.045f, DR, DG, DB);                               /* kivrik kuyruk */
    part(m, 0, 0.66f, -0.60f, 0.022f, 0.04f, 0.022f, DR, DG, DB);

    part(m, 0, 0.65f, 0.62f, 0.23f, 0.21f, 0.18f, BR, BG, BB);                                   /* bas */
    part(m, 0, 0.85f, 0.60f, 0.19f, 0.025f, 0.15f, LR, LG, LB);                                  /* alin */
    part(m, 0, 0.47f, 0.64f, 0.18f, 0.03f, 0.14f, LR, LG, LB);                                   /* cene alti */
    part(m, 0, 0.57f, 0.84f, 0.14f, 0.095f, 0.06f, 252, 186, 190);                               /* burun */
    part(m, 0, 0.57f, 0.905f, 0.125f, 0.08f, 0.012f, DR, DG, DB);                                /* burun diski */
    for (int s = -1; s <= 1; s += 2) {
        part(m, s * 0.236f, 0.62f, 0.64f, 0.012f, 0.13f, 0.12f, LR, LG, LB);                     /* yanak */
        part(m, s * 0.045f, 0.58f, 0.920f, 0.022f, 0.03f, 0.006f, 100, 48, 62);                  /* burun delikleri */
        part(m, s * 0.16f, 0.885f, 0.56f, 0.065f, 0.035f, 0.065f, DR, DG, DB);                   /* kulak */
        part(m, s * 0.205f, 0.915f, 0.56f, 0.030f, 0.045f, 0.05f, DR, DG, DB);                   /* kulak ucu */
        part(m, s * 0.10f, 0.71f, 0.805f, 0.042f, 0.04f, 0.008f, 250, 250, 250);                 /* goz agi */
        part(m, s * 0.10f, 0.71f, 0.816f, 0.022f, 0.03f, 0.006f, 28, 16, 22);                    /* gozbebegi */
        part(m, s * 0.10f, 0.765f, 0.806f, 0.05f, 0.011f, 0.006f, DR, DG, DB);                   /* kas */
    }
}
static void draw_mobs(void) {
    for (int i = 0; i < MAXMOB; i++) {
        Mob *m = &mobs[i];
        if (!m->alive || !in_view(m->e.x, m->e.y + 1, m->e.z, 1.6f)) continue;
        float sw = sinf(m->anim) * clampf(sqrtf(m->e.vx * m->e.vx + m->e.vz * m->e.vz), 0, 1);
        if (m->type == MOB_SHEERHA) draw_sheerha(m, sw);
        else if (m->type == MOB_SHEEP) draw_sheep(m, sw);
        else if (m->type == MOB_GOAT) draw_goat(m, sw);
        else if (m->type == MOB_VILLAGER) {
            static const u8 R[4][3] = {{130, 86, 54}, {70, 110, 70}, {150, 60, 55}, {80, 80, 140}};
            const u8 *c = R[m->home & 3];
            part(m, -0.12f, 0.2f, sw * 0.16f, 0.1f, 0.2f, 0.11f, 60, 45, 35);
            part(m, 0.12f, 0.2f, -sw * 0.16f, 0.1f, 0.2f, 0.11f, 60, 45, 35);
            part(m, 0, 0.88f, 0, 0.27f, 0.5f, 0.18f, c[0], c[1], c[2]);               /* cuppe */
            part(m, 0, 1.12f, 0.22f, 0.34f, 0.09f, 0.1f, c[0] * 3 / 4, c[1] * 3 / 4, c[2] * 3 / 4); /* kavusuk kollar */
            part(m, 0, 1.62f, 0, 0.23f, 0.26f, 0.22f, 205, 150, 115);                 /* bas */
            part(m, 0, 1.56f, 0.26f, 0.05f, 0.11f, 0.05f, 180, 122, 94);              /* burun */
            part(m, 0, 1.72f, 0.23f, 0.17f, 0.025f, 0.01f, 60, 40, 25);               /* kas */
            part(m, -0.09f, 1.66f, 0.23f, 0.035f, 0.03f, 0.01f, 40, 110, 50);
            part(m, 0.09f, 1.66f, 0.23f, 0.035f, 0.03f, 0.01f, 40, 110, 50);
        }
        else if (m->type == MOB_ZOMBIE) {
            part(m, -0.13f, 0.36f, sw * 0.22f, 0.11f, 0.36f, 0.12f, 70, 66, 62);
            part(m, 0.13f, 0.36f, -sw * 0.22f, 0.11f, 0.36f, 0.12f, 70, 66, 62);
            part(m, 0, 1.05f, 0, 0.25f, 0.34f, 0.15f, 122, 84, 52);
            part(m, 0, 1.64f, 0, 0.25f, 0.25f, 0.25f, 108, 150, 84);
            part(m, -0.10f, 1.68f, 0.26f, 0.05f, 0.035f, 0.01f, 200, 30, 20);
            part(m, 0.10f, 1.68f, 0.26f, 0.05f, 0.035f, 0.01f, 200, 30, 20);
            part(m, 0, 1.52f, 0.26f, 0.11f, 0.03f, 0.01f, 40, 50, 30);
            float up = clampf(m->windup / 0.35f, 0, 1);                      /* saldiri hazirligi: kollar kalkar */
            float hit = clampf((m->atk - 0.65f) / 0.25f, 0, 1);              /* vurus: kollar ileri savrulur */
            float ay = up * 0.55f - hit * 0.35f, az = -up * 0.18f + hit * 0.28f;
            part(m, -0.34f, 1.24f + sw * 0.04f + ay, 0.28f + az, 0.09f, 0.09f, 0.34f, 96, 134, 74);
            part(m, 0.34f, 1.24f - sw * 0.04f + ay, 0.28f + az, 0.09f, 0.09f, 0.34f, 96, 134, 74);
        } else draw_pig(m, sw);
    }
}

/* ---------------- KARA SHEERHA cizimi ---------------- */
static float bjx, bjy, bjz;
static void ebox(float cx, float cy, float cz, float hx, float hy, float hz, float yw, int r, int g, int b) {
    int sd = cur_dim; cur_dim = 0; /* parlayan parca: karanlik tonu uygulanmaz */
    box(cx, cy, cz, hx, hy, hz, yw, r, g, b);
    cur_dim = sd;
}
static void bpart(float lx, float ly, float lz, float hx, float hy, float hz, int r, int g, int b) {
    float w = boss.yaw, fx = -sinf(w), fz = -cosf(w), rx = cosf(w), rz = -sinf(w);
    if (boss.hurt > 0) { r = 255; g /= 3; b /= 3; }
    box(boss.x + rx * lx + fx * lz + bjx, boss.y + ly + bjy, boss.z + rz * lx + fz * lz + bjz, hx, hy, hz, w, r, g, b);
}
static void bglow(float lx, float ly, float lz, float hx, float hy, float hz, int r, int g, int b) {
    float w = boss.yaw, fx = -sinf(w), fz = -cosf(w), rx = cosf(w), rz = -sinf(w);
    ebox(boss.x + rx * lx + fx * lz + bjx, boss.y + ly + bjy, boss.z + rz * lx + fz * lz + bjz, hx, hy, hz, w, r, g, b);
}
static void draw_boss_body(void) {
    float r = boss.rise, tk = 0.55f + 0.45f * r, rear = boss.rear, k = 1.0f - r;
    float sink = boss.state == BS_DEAD ? clampf(boss.t / 4.5f, 0, 1) : 0, sh = boss.shk * 0.07f;
    float pulse = 0.5f + 0.5f * sinf(gt * 9);
    bjx = sinf(gt * 63) * sh; bjz = cosf(gt * 57) * sh; bjy = -sink * 2.4f + rear * 0.35f;
    int sd = cur_dim;
    if (boss.light > 0.4f) cur_dim = 0; /* arena yanarken govde gercek renkleriyle gorunur */
    for (int s = -1; s <= 1; s += 2) { /* tank palet(ler)i ve tekerler */
        bpart(s * 1.55f, 0.55f * tk, 0, 0.42f, 0.55f * tk, 2.0f, 24, 24, 30);
        bpart(s * 1.55f, 1.14f * tk, 0, 0.5f, 0.06f, 2.1f, 40, 40, 48);
        for (int w = 0; w < 4; w++) {
            float z = -1.35f + w * 0.9f, ang = boss.wheel + w * 0.9f;
            bpart(s * 1.98f, 0.5f * tk, z, 0.07f, 0.38f * tk, 0.38f, 72, 74, 84);
            bpart(s * 2.06f, 0.5f * tk + 0.22f * tk * sinf(ang), z + 0.22f * cosf(ang), 0.05f, 0.07f, 0.07f, 210, 210, 220);
        }
    }
    bpart(0, 0.95f * tk, -0.1f, 1.25f, 0.35f * tk, 1.9f, 40, 40, 48);                        /* alt govde */
    bpart(0, 1.45f * tk + 0.1f, -0.15f, 1.15f, 0.25f * tk + 0.05f, 1.7f, 80, 82, 94);         /* kabuk: uc kat */
    bpart(0, 1.85f * tk + 0.2f * r, -0.15f, 0.9f, 0.2f * tk + 0.03f, 1.35f, 70, 72, 84);
    bpart(0, 2.15f * tk + 0.3f * r, -0.15f, 0.55f, 0.15f * tk, 0.9f, 104, 106, 120);
    for (int i = -1; i <= 1; i++) bpart(i * 0.45f, 2.3f * tk + 0.3f * r, -0.15f, 0.12f, 0.03f, 0.3f, 56, 58, 68); /* kabuk plakalari */
    bpart(0, 0.9f * tk, -2.05f, 0.22f, 0.2f * tk, 0.3f, 30, 30, 36);                          /* kuyruk */
    if (r > 0.1f) { /* kafa: buyuk, kara, kucuk boynuzlu, iki kucuk goz */
        float hz = lerp(0.2f, 2.25f, r), hy = 1.2f + 0.3f * r + rear * 0.9f, op = boss.openM;
        int er = 255, eg = 40, eb = 25; float es = 0.11f;
        switch (boss.state) {
        case BS_WAKE: er = 150 + (int)(90 * pulse); eg = 80; eb = 10; break;
        case BS_HUNT: er = 255; eg = 200; eb = 50; break;
        case BS_BLINK: case BS_STARE: er = 255; eg = 245; eb = 150; es = 0.15f; break;
        case BS_DEAD: er = 90; eg = 20; eb = 10; es = 0.08f; break;
        default: break;
        }
        bpart(0, hy - 0.1f, hz * 0.55f, 0.55f, 0.5f, 0.35f + hz * 0.3f, 22, 22, 28);        /* boyun */
        bpart(0, hy, hz, 0.85f, 0.7f, 0.8f, 30, 30, 38);                                      /* kafa */
        bpart(0, hy - 0.55f - 0.25f * op, hz + 0.2f, 0.7f, 0.18f, 0.62f, 22, 22, 28);        /* alt cene */
        bpart(0, hy + 0.38f, hz + 0.78f, 0.8f, 0.08f, 0.05f, 14, 14, 18);                    /* kas cizgisi */
        for (int s = -1; s <= 1; s += 2) {
            bpart(s * 0.62f, hy + 0.82f, hz - 0.1f, 0.16f, 0.22f, 0.16f, 20, 20, 26);        /* boynuzlar */
            bpart(s * 0.66f, hy + 1.1f, hz - 0.1f, 0.09f, 0.14f, 0.09f, 54, 54, 64);
            bglow(s * 0.42f, hy + 0.22f, hz + 0.82f, es, es, 0.02f, er, eg, eb);             /* gozler */
        }
        bpart(0, hy - 0.3f - 0.1f * op, hz + 0.81f, 0.5f, 0.1f + 0.1f * op, 0.02f, 8, 6, 8); /* agiz */
        if (op > 0.05f) bglow(0, hy - 0.3f - 0.1f * op, hz + 0.83f, 0.4f * op, 0.08f + 0.08f * op, 0.02f, 255, 150 + (int)(90 * pulse), 40);
    }
    if (k > 0.03f) { /* uyurken: kalkik gri uzuvlar ve ustte turuncu isik cizgileri */
        for (int s = -1; s <= 1; s += 2)
            for (int q = -1; q <= 1; q += 2) bpart(s * 2.2f, 0.9f + 0.4f * k, q * 1.0f, 0.1f, 0.35f + 0.5f * k, 0.1f, 70, 72, 82);
        for (int i = 0; i < 6; i++) {
            float a = i * 1.047f + 0.3f;
            ebox(boss.x + cosf(a) * 2.7f, boss.y + 3.3f + 0.4f * sinf((float)i + gt * 2), boss.z + sinf(a) * 2.7f, 0.05f, 0.7f * k, 0.05f, 0, 255, 130, 20);
        }
    }
    cur_dim = sd;
}
static void draw_boss_beam(void) {
    float fx = -sinf(boss.yaw), fz = -cosf(boss.yaw), cp = cosf(boss.aimP), sp = sinf(boss.aimP);
    float dx = fx * cp, dy = sp, dz = fz * cp;
    float mx = boss.x + fx * BEAM_FWD, my = boss.y + BEAM_Y, mz = boss.z + fz * BEAM_FWD;
    float pulse = 0.5f + 0.5f * sinf(gt * 50);
    for (float L = 0.4f; L < boss.beamLen; L += 0.9f) {
        ebox(mx + dx * L, my + dy * L, mz + dz * L, 0.28f, 0.28f, 0.28f, 0, 255, 70 + (int)(80 * pulse), 30);
        ebox(mx + dx * L, my + dy * L, mz + dz * L, 0.13f, 0.13f, 0.13f, 0, 255, 240, 200);
    }
    if (boss.beamHit) { float e = 0.55f + 0.2f * pulse; ebox(mx + dx * boss.beamLen, my + dy * boss.beamLen, mz + dz * boss.beamLen, e, e, e, 0, 255, 160, 60); }
}
static void draw_boss_warn(void) { /* hucum yolu: yerde kirmizi serit */
    float yw = atan2f(boss.dirx, boss.dirz), pulse = 0.5f + 0.5f * sinf(gt * 30);
    int n = (int)(boss.rushTot / 2.0f);
    for (int i = 1; i <= n; i++)
        ebox(boss.x + boss.dirx * i * 2.0f, boss.y + 0.08f, boss.z + boss.dirz * i * 2.0f, 1.4f, 0.04f, 1.0f, yw, 200 + (int)(55 * pulse), 20, 20);
}
static void draw_boss_portal(void) {
    float cx = boss.cx + 0.5f, cz = boss.cz + 0.5f, y0 = (float)boss.cy;
    if (!in_view(cx, y0 + 2, cz, 4.0f)) return;
    if (fin.stage >= 2) return; /* portal patladi */
    int gl = fin.stage == 1;    /* ilk cekirdek: portal bozulur, parazit yapar */
    for (int k = 0; k < 8; k++) {
        float ph = gt * 2.0f + k * 0.8f, jx = 0;
        int r = 90 + (int)(70 * sinf(ph)), g = 20 + (int)(30 * sinf(ph * 1.3f)), b = 200 + (int)(55 * sinf(ph * 0.7f));
        if (gl) {
            u32 hv = hsh(k, (int)(gt * 12.0f), 3);
            if (hv % 5 == 0) continue;                                  /* kopan satirlar */
            jx = (float)((int)((hv >> 4) % 100) - 50) * (fin.glitch > 0 ? 0.012f : 0.004f);
            if (hv % 7 == 0) { r = 255; g = 40; b = 70; }              /* kirmizi parazit */
            else if (hv % 11 == 0) { r = 40; g = 255; b = 120; }
        }
        ebox(cx + jx, y0 + 0.25f + k * 0.5f, cz, 1.48f, 0.25f, 0.06f, 0, r, g, b);
    }
    ebox(cx + sinf(gt * 2) * 0.8f, y0 + 2.0f + sinf(gt * 1.7f) * 1.2f, cz, 0.3f, 0.3f, 0.07f, 0, 230, 160, 255);
}
static void draw_boss(void) {
    if (cur_dim != 1 || !boss.on) return;
    baton = 1;
    if (boss.dead) draw_boss_portal();
    else {
        if (in_view(boss.x, boss.y + 1.5f, boss.z, 6.5f)) draw_boss_body();
        if (boss.beamOn) draw_boss_beam();
        if (boss.state == BS_FIGHT && boss.atk == BA_REV && boss.at >= boss_lock_t()) draw_boss_warn();
    }
    bat_flush(); baton = 0;
}

/* ---------------- KARA SEYTAN cizimi: dev kafa + iki el ---------------- */
static u32 void_sky(void) {
    float r = dev.on ? clampf(dev.roar, 0, 1) : 0.0f; /* yalnizca kukremede kisa kirmizi kivilcim */
    return RGBA(28 + (int)(22 * r), 15, 46 + (int)(4 * r), 255); /* koyu mor: kapkara Seytan siluetinin secilebilmesi icin biraz acildi */
}
static void dpart(float ox, float oy, float oz, float yw, float lx, float ly, float lz, float hx, float hy, float hz, int r, int g, int b, int glow) {
    float fx = -sinf(yw), fz = -cosf(yw), rx = cosf(yw), rz = -sinf(yw);
    float x = ox + rx * lx + fx * lz, y = oy + ly, z = oz + rz * lx + fz * lz;
    /* govde parcalari koyu gok onunde secilsin diye (boyut karartmasi uygulanmadan) biraz aydinlatilir */
    if (!glow) { r = r * 8 / 5 + 6; g = g * 8 / 5 + 4; b = b * 8 / 5 + 10; }
    if (glow) ebox(x, y, z, hx, hy, hz, yw, r, g, b);
    else { int d_ = cur_dim; cur_dim = 0; box(x, y, z, hx, hy, hz, yw, r, g, b); cur_dim = d_; }
}
static float devil_open(void) { /* agiz acikligi 0..1 */
    float op = clampf(0.30f + dev.roar * 0.7f + 0.08f * sinf(gt * 1.1f), 0, 1);
    if (dev.hs == HS_FLY) op = 1.0f;
    else if (dev.hs == HS_CHARGE) op = clampf(0.50f + 0.12f * sinf(dev.ht * 48.0f), 0, 1); /* agiz yari acik, cene titrer (bagirmaz) */
    else if (dev.hs == HS_GRAB) op = 0.62f + 0.14f * sinf(gt * 4.5f); /* ciger */
    else if (dev.hs == HS_STUN) op = 0.55f;
    return op;
}
static void dwp(float yw, float ox, float oy, float oz, float lx, float ly, float lz, float *x, float *y, float *z) {
    float fx = -sinf(yw), fz = -cosf(yw), rx = cosf(yw), rz = -sinf(yw);
    *x = ox + rx * lx + fx * lz; *y = oy + ly; *z = oz + rz * lx + fz * lz;
}
/* gozler: kafanin on yuzunde, agzin ust kosesinin hemen ustunde, kucucuk */
#define DEV_EYE_X 9.0f
#define DEV_EYE_Y 2.4f
#define DEV_EYE_Z 9.3f
/* MUTSUZ agiz: ust kenar kemer seklinde, kose asagi sarkik. (x yerel yatay konum) */
static float devil_lip_top(float x) { float u = x / 12.0f; return -1.0f - 8.0f * u * u; }
static float devil_lip_bot(float x, float jo) { float u = x / 12.0f; return -13.0f - 10.0f * u * u + jo; }
static float devil_chin_bot(float x, float jo) { float u = fabsf(x) / 14.0f; if (u > 1) u = 1; return -33.0f + 8.0f * powf(u, 1.4f) + jo; } /* sivri cene: U ile V arasi */
/* yerel yukseklikte (yy) agzin yari genisligi (asit / kabarciklar icin) */
static float devil_mouth_hw(float yy, float jo) { (void)jo; return 12.0f * sqrtf(clampf((-1.0f - yy) / 8.0f, 0, 1)); }
static void devil_eye_col(int *r, int *g, int *b) {
    float pulse = 0.5f + 0.5f * sinf(gt * 3.0f);
    *r = 235; *g = 230; *b = 225;                                                              /* normal: soluk beyaz */
    if (dev.hs == HS_CHARGE && sinf(dev.ht * dev.ht * 18.0f) > 0) { *r = 255; *g = 70; *b = 50; } /* sarj: yanip soner */
    else if (dev.hs == HS_FLY || dev.hs == HS_GRAB) { *r = 255; *g = 40; *b = 30; }            /* hucum / yakalama: kor kirmizi */
    else if (dev.hs == HS_STUN) { *r = 90; *g = 120 + (int)(60 * pulse); *b = 255; }           /* sersem: soluk mavi */
    else if (dev.boost > 0) { *r = 255; *g = 120 + (int)(60 * pulse); *b = 20; }               /* hizli: turuncu */
    if (dev.hurt > 0 && dev.hhand == 2) { *r = 255; *g = *b = 60; }                            /* vurulunca kirmizi */
}
/* KARA SEYTAN kafasi (cizimdeki gibi): kapkara, duz tepeli kafa; yanlarda kisa boynuzlar, iki kucucuk goz,
 * kocaman acik agiz (beyaz ic) ve onu cevreleyen kalin, V seklinde kara cene. Baska hicbir sey yok. */
static void draw_devil_head(void) {
    float yw = dev.hyaw, ox = dev.hx, oy = dev.hy, oz = dev.hz;
    float k = dev.hs == HS_CHARGE ? clampf(dev.ht / HEAD_CHARGE_T, 0, 1) : 0.0f;
    float heat = (dev.hs == HS_FLY || dev.hs == HS_GRAB) ? 1.0f : (dev.hs == HS_CHARGE ? k : clampf(dev.roar, 0, 1) * 0.6f);
    float op = devil_open(), jo = (1.0f - op) * 8.0f; /* alt cene: agiz actikca asagi iner */
    int hit = dev.hurt > 0 && dev.hhand == 2;
    int er, eg, eb;
    devil_eye_col(&er, &eg, &eb);
    /* agiz ici beyaz; isinirken (sarj, hucum, yakalama) kizarir */
    int wr = 245 + (int)(10 * heat), wg = 240 - (int)(175 * heat), wb = 235 - (int)(195 * heat);
    if (hit) { wr = 255; wg = 120; wb = 120; }
    int bk = hit ? 70 : 0; /* vurulunca kara kafa bir an koyu kirmizi yanar */
#define DP(lx, ly, lz, hx, hy, hz, r, g, b) dpart(ox, oy, oz, yw, lx, ly, lz, hx, hy, hz, r, g, b, 1)
    /* kafatasi: duz tepeli kapkara blok */
    DP(0, 6.5f, -1, 13, 6.5f, 10, bk, 0, 0);
    /* yanaklar */
    for (int s = -1; s <= 1; s += 2) { /* yan duvarlar: agzin sarkik koselerini ve buyuk cenenin yanlarini kapatir */
        float yb = devil_chin_bot(14.0f, jo);
        DP(s * 13.6f, (0.5f + yb) * 0.5f, 3.5f, 1.5f, (0.5f - yb) * 0.5f, 5.5f, bk, 0, 0);
    }
    /* boynuzlar: sagdaki uzun ve kivrik, soldaki kisa */
    DP(14.6f, 8.6f, -1, 1.9f, 2.6f, 1.9f, bk, 0, 0);
    DP(16.3f, 12.6f, -1.5f, 1.5f, 2.4f, 1.5f, bk, 0, 0);
    DP(18.0f, 16.4f, -2, 1.1f, 2.1f, 1.1f, bk, 0, 0);
    DP(19.6f, 19.8f, -2.5f, 0.6f, 1.7f, 0.6f, bk, 0, 0);
    DP(-14.5f, 8.4f, -1, 1.8f, 2.2f, 1.8f, bk, 0, 0);
    DP(-15.9f, 11.5f, -1.5f, 1.3f, 1.7f, 1.3f, bk, 0, 0);
    /* mutsuz agiz: kemer seklindeki beyaz ic; ustte ince dudak, altta kocaman cene (hepsi kapkara) */
    for (int i = 0; i < 13; i++) {
        float x = -12.0f + 2.0f * i;
        float yt = devil_lip_top(x), yb = devil_lip_bot(x, jo), yc = devil_chin_bot(x, jo);
        DP(x, (yt + yb) * 0.5f, -2, 1.15f, (yt - yb) * 0.5f, 0.5f, wr, wg, wb);        /* beyaz ic */
        DP(x, (0.5f + yt) * 0.5f, 3.5f, 1.15f, (0.5f - yt) * 0.5f + 0.1f, 5.5f, bk, 0, 0); /* ust dudak */
        DP(x, (yb + 0.3f + yc) * 0.5f, 4.0f, 1.15f, (yb + 0.3f - yc) * 0.5f, 7.0f - 2.0f * fminf(fabsf(x) / 12.0f, 1.0f), bk, 0, 0); /* sivri cene: ortada one cikik, yanlara dogru kafayla birlesir */
    }
    /* iki kucucuk, korkunc goz (ince kara gozbebegi cizgisiyle) */
    for (int s = -1; s <= 1; s += 2) {
        DP(s * DEV_EYE_X, DEV_EYE_Y, DEV_EYE_Z, 0.9f, 0.4f, 0.15f, er, eg, eb);
        DP(s * DEV_EYE_X, DEV_EYE_Y, DEV_EYE_Z + 0.18f, 0.12f, 0.38f, 0.1f, 0, 0, 0);
    }
#undef DP
}
/* translucent efektler: goz parilti, kara duman, sarj enerjisi, hucum izi, sok dalgasi, yakalama (asit ve kabarciklar) */
static void draw_devil_fx(void) {
    float yw = dev.hyaw, ox = dev.hx, oy = dev.hy, oz = dev.hz;
    float k = dev.hs == HS_CHARGE ? clampf(dev.ht / HEAD_CHARGE_T, 0, 1) : 0.0f;
    float spd = sqrtf(dev.hvx * dev.hvx + dev.hvy * dev.hvy + dev.hvz * dev.hvz);
    float wx, wy, wz;
    int er, eg, eb;
    devil_eye_col(&er, &eg, &eb);
    /* 1) kucuk gozlerin etrafinda soluk parilti: kapkara kafada gozler uzaktan da secilsin */
    for (int s = -1; s <= 1; s += 2) {
        box_alpha = 80;
        dpart(ox, oy, oz, yw, s * DEV_EYE_X, DEV_EYE_Y, DEV_EYE_Z + 0.4f, 1.7f, 0.9f, 0.1f, er, eg, eb, 1);
    }
    /* 2) yukselen kara duman */
    for (int i = 0; i < 12; i++) {
        float p = fmodf(gt * 0.22f + i * 0.0833f, 1.0f), a = i * 2.39996f + gt * 0.4f, r_ = 9.0f + p * 9.0f, sz = 1.5f + p * 3.0f;
        box_alpha = (int)(110 * (1.0f - p));
        ebox(ox + cosf(a) * r_, oy + 12.0f + p * 26.0f, oz + sinf(a) * r_, sz, sz, sz, a, 0, 0, 0);
    }
    /* 3) sarj: enerji kureleri kafaya dogru toplanir, agizda kor topu buyur */
    if (dev.hs == HS_CHARGE) {
        float pulse = 0.5f + 0.5f * sinf(gt * 3.0f);
        float R = 46.0f * (1.0f - sm(k)) + 12.0f, s2 = 0.7f + 1.3f * k;
        for (int i = 0; i < 18; i++) {
            float a = i * 2.39996f + gt * 3.5f, yy = sinf(i * 1.7f + gt * 2.3f) * R * 0.6f, rr = sqrtf(fmaxf(R * R - yy * yy, 0.0f));
            box_alpha = (int)(120 + 100 * k);
            ebox(ox + cosf(a) * rr, oy + 4.0f + yy, oz + sinf(a) * rr, s2, s2, s2, a, 220, 40 + (int)(80 * pulse), 120);
        }
        dwp(yw, ox, oy, oz, 0, -6.0f, 4.0f, &wx, &wy, &wz);
        box_alpha = (int)(90 + 110 * k);
        ebox(wx, wy, wz, 1.0f + 4.0f * k, 1.0f + 4.0f * k, 1.0f + 4.0f * k, gt, 255, 80, 30);
    }
    /* 4) hucum izi: gozlerden kor cizgisi ve arkadan kara duman */
    if (spd > 8.0f && (dev.hs == HS_FLY || dev.hs == HS_BACK)) {
        float ivx = -dev.hvx / spd, ivy = -dev.hvy / spd, ivz = -dev.hvz / spd, sp = clampf(spd * 0.045f, 1.0f, 3.4f);
        for (int s = -1; s <= 1; s += 2) {
            dwp(yw, ox, oy, oz, s * DEV_EYE_X, DEV_EYE_Y, DEV_EYE_Z + 0.5f, &wx, &wy, &wz);
            for (int j = 1; j <= 9; j++) {
                float f = 1.0f - j / 10.0f, sz = 0.25f + 0.85f * f;
                box_alpha = (int)(210 * f);
                ebox(wx + ivx * sp * j, wy + ivy * sp * j, wz + ivz * sp * j, sz, sz, sz, 0, 255, 50 + (int)(120 * f), 40);
            }
        }
        for (int j = 1; j <= 8; j++) {
            float f = 1.0f - j / 9.0f, sz = 1.0f + 5.0f * f;
            box_alpha = (int)(110 * f);
            ebox(ox + ivx * sp * j * 2.4f, oy + 4.0f + ivy * sp * j * 2.4f, oz + ivz * sp * j * 2.4f, sz, sz, sz, j, 0, 0, 0);
        }
    }
    /* 5) sok dalgasi: hucumun basinda, vurulunca, isirinca ve tukurunce genisleyen halka */
    if (dev.wave > 0.0f) {
        float rad = 4.0f + (1.0f - dev.wave) * 40.0f;
        box_alpha = (int)(230 * clampf(dev.wave, 0, 1));
        for (int i = 0; i < 24; i++) {
            float a = i * (2 * PI / 24);
            dwp(yw, ox, oy, oz, cosf(a) * rad, 2.0f + sinf(a) * rad, 4.0f, &wx, &wy, &wz);
            ebox(wx, wy, wz, 1.0f, 1.0f, 1.0f, yw, 255, 70, 60);
        }
    }
    /* 6) agizda: sindirim asidi ve kabarciklar (V seklindeki agizin genisligine gore kirpilir) */
    if (dev.hs == HS_GRAB) {
        float lvl = clampf(dev.gtm / GRAB_DIGEST_T, 0, 1), jo = (1.0f - devil_open()) * 8.0f;
        float ay = -12.5f + jo + 6.0f * sm(lvl), aw = fmaxf(1.5f, devil_mouth_hw(ay, jo) - 0.5f);
        box_alpha = 110;
        dpart(ox, oy, oz, yw, 0, ay, 3.5f, aw, 0.12f, 5.2f, 90, 190, 70, 1);
        for (int i = 0; i < 10; i++) {
            float p = fmodf(gt * 0.5f + i * 0.1f, 1.0f), sz = 0.3f + 0.3f * sinf(i * 2.7f + 1.0f);
            float by = -12.5f + jo + p * 9.0f, bw = fmaxf(1.0f, devil_mouth_hw(by, jo) - 1.0f);
            box_alpha = (int)(150 * (1.0f - p));
            dpart(ox, oy, oz, yw, sinf(i * 5.3f) * bw * 0.9f, by, 1.0f + (0.5f + 0.5f * sinf(i * 3.1f)) * 7.0f, fabsf(sz), fabsf(sz), fabsf(sz), 150, 230, 90, 1);
        }
    }
    box_alpha = 255;
}
static void draw_devil_hand(int h) {
    float yw = dev.yaw, side = h ? 1.0f : -1.0f;
    float ox = dev.h[h][0], oy = dev.h[h][1], oz = dev.h[h][2];
    float pulse = 0.5f + 0.5f * sinf(gt * 6.0f + h);
    int fl = (dev.hurt > 0 && dev.hhand == h) ? 1 : 0;               /* vurulunca el kizarir */
    /* eller de kapkara; yalnizca yerde yatan elin avucunda zayif nokta parlar */
#define DP(lx, ly, lz, hx, hy, hz, r, g, b) dpart(ox, oy, oz, yw, lx, ly, lz, hx, hy, hz, fl ? 255 : (r), fl ? 30 : (g), fl ? 30 : (b), 1)
    if (dev.atk == 3 && dev.hand == h && dev.at <= 3.2f && !dev.dead)  /* yerde yatan el: avucta parlayan zayif nokta */
        DP(0, 2.8f, -1, 4.0f, 0.3f, 4.0f, 255, 70 + (int)(150 * pulse), 40);
    DP(0, 0, 0, 6.5f, 2.0f, 7.5f, 0, 0, 0);                          /* avuc */
    DP(0, 1.9f, -1, 5.5f, 0.6f, 6.0f, 0, 0, 0);
    DP(0, 0, -10, 4.2f, 3.2f, 3.0f, 0, 0, 0);                        /* bilek */
    DP(0, 0, -15, 3.0f, 2.4f, 3.0f, 0, 0, 0);
    for (int i = 0; i < 4; i++) {
        float x = -4.9f + i * 3.25f, ln = (i == 1 || i == 2) ? 1.0f : 0.85f;
        DP(x, -0.4f, 10.5f * ln, 1.3f, 1.5f, 4.2f * ln, 0, 0, 0);       /* parmak eklemleri */
        DP(x, -1.4f, 16.0f * ln, 1.15f, 1.3f, 3.2f * ln, 0, 0, 0);
        DP(x, -2.2f, 20.0f * ln + 1.0f, 0.55f, 0.6f, 1.6f, 0, 0, 0);    /* pence */
    }
    DP(side * 8.0f, -0.4f, 3.5f, 1.8f, 1.7f, 3.8f, 0, 0, 0);         /* bas parmak */
    DP(side * 8.0f, -1.4f, 8.0f, 0.6f, 0.6f, 1.6f, 0, 0, 0);
#undef DP
}
static void draw_devil(void) {
    if (cur_dim != 3 || !dev.on) return;
    float sfar = cam.far; cam.far = 260.0f;  /* Seytan uzaktan da cizilsin */
    sceGuDisable(GU_FOG);
    baton = 1;
    if (in_view(dev.hx, dev.hy, dev.hz, 48.0f)) draw_devil_head();
    for (int h = 0; h < 2; h++)
        if (in_view(dev.h[h][0], dev.h[h][1], dev.h[h][2], 28.0f)) draw_devil_hand(h);
    if (dev.atk == 1 || dev.atk == 2) { /* yerdeki kirmizi halka: el nereye inecek */
        float pulse = 0.5f + 0.5f * sinf(gt * (dev.atk == 2 ? 40.0f : 14.0f));
        for (int i = 0; i < 14; i++) {
            float a = i * (2 * PI / 14);
            ebox(dev.ax + cosf(a) * 4.8f, dev.gy + 0.12f, dev.az + sinf(a) * 4.8f, 0.9f, 0.05f, 0.9f, 0, 255, 40 + (int)(60 * pulse), 30);
        }
        ebox(dev.ax, dev.gy + 0.12f, dev.az, 1.2f, 0.05f, 1.2f, 0, 255, 40 + (int)(60 * pulse), 30);
    }
    bat_flush();
    sceGuEnable(GU_BLEND); sceGuDepthMask(GU_TRUE); /* translucent efektler */
    if (in_view(dev.hx, dev.hy, dev.hz, 70.0f)) draw_devil_fx();
    bat_flush(); box_alpha = 255;
    sceGuDepthMask(GU_FALSE); sceGuDisable(GU_BLEND);
    baton = 0;
    sceGuEnable(GU_FOG); cam.far = sfar;
}
static void item_sprite(float cx, float cy, float cz, float hs, float yw, int tile) {
    V3 *v = sceGuGetMemory(6 * sizeof(V3));
    float sn = sinf(yw), cs = cosf(yw), ax = cs * hs, az = -sn * hs;
    static const int T[6] = {0, 1, 2, 0, 2, 3};
    float px[4] = {cx - ax, cx + ax, cx + ax, cx - ax}, py[4] = {cy - hs, cy - hs, cy + hs, cy + hs};
    float pz[4] = {cz - az, cz + az, cz + az, cz - az}, uu[4] = {0, 1, 1, 0}, vv[4] = {1, 1, 0, 0};
    for (int t = 0; t < 6; t++) {
        int k = T[t];
        tile_uv(tile, uu[k], vv[k], &v[t].u, &v[t].v);
        v[t].c = (cur_dim && cur_dim != 4) ? RGBA(130, 105, 170, 255) : 0xFFFFFFFF; v[t].x = px[k]; v[t].y = py[k]; v[t].z = pz[k];
    }
    sceGumDrawArray(GU_TRIANGLES, VT3, 6, 0, v);
}
static void draw_items(void) {
    sceGuEnable(GU_TEXTURE_2D);
    for (int i = 0; i < MAXITEM; i++) {
        Item *it = &items[i];
        if (!it->alive || !in_view(it->e.x, it->e.y, it->e.z, 0.6f)) continue;
        float bob = sinf(gt * 3 + i) * 0.05f;
        if (!flat_icon(it->id)) {
            box_id = it->id;
            box(it->e.x, it->e.y + 0.2f + bob, it->e.z, 0.14f, 0.14f, 0.14f, gt * 2, 255, 255, 255);
            box_id = 0;
        } else {
            int t = flat_tile(it->id);
            item_sprite(it->e.x, it->e.y + 0.28f + bob, it->e.z, 0.22f, gt * 2, t);
            item_sprite(it->e.x, it->e.y + 0.28f + bob, it->e.z, 0.22f, gt * 2 + 1.5708f, t);
        }
    }
    sceGuDisable(GU_TEXTURE_2D);
}
static void core_sprite(float cx, float cy, float cz, float hs, float yw, int tile, u32 col) { /* renk verilebilen esya sprite'i */
    V3 *v = sceGuGetMemory(6 * sizeof(V3));
    float sn = sinf(yw), cs = cosf(yw), ax = cs * hs, az = -sn * hs;
    static const int T[6] = {0, 1, 2, 0, 2, 3};
    float px[4] = {cx - ax, cx + ax, cx + ax, cx - ax}, py[4] = {cy - hs, cy - hs, cy + hs, cy + hs};
    float pz[4] = {cz - az, cz + az, cz + az, cz - az}, uu[4] = {0, 1, 1, 0}, vv[4] = {1, 1, 0, 0};
    for (int t = 0; t < 6; t++) {
        int k = T[t];
        tile_uv(tile, uu[k], vv[k], &v[t].u, &v[t].v);
        v[t].c = col; v[t].x = px[k]; v[t].y = py[k]; v[t].z = pz[k];
    }
    sceGumDrawArray(GU_TRIANGLES, VT3, 6, 0, v);
}
/* ortada curuyen DUNYA CEKIRDEGI ve ondan sana uzanan isin */
static void draw_eon_world(void) {
    if (cur_dim != 3 || eon.phase < 2) return;
    float x, y, z, sfar = cam.far;
    eon_core_pos(&x, &y, &z);
    float rot = eon.phase == 2 ? eon.rot : 1.0f, ch = eon.phase == 3 ? clampf(eon.t / EON_CHARGE_T, 0, 1) : (eon.phase == 4 ? 1.0f : 0.0f);
    if (ch > 0 && ch < 1.0f) { x += sinf(gt * 70.0f) * 0.15f * ch; y += sinf(gt * 83.0f) * 0.15f * ch; } /* sarjda titrer */
    float hs = 1.5f * (1.0f - 0.25f * rot);
    cam.far = 260.0f;
    if (in_view(x, y, z, 6.0f)) {
        int r = 255 - (int)(150 * rot), g = 255 - (int)(175 * rot), b = 255 - (int)(205 * rot); /* taze: parlak, kuruyunca kahve-gri */
        r += (int)((255 - r) * ch); g += (int)((255 - g) * ch); b += (int)((255 - b) * ch);   /* sarjda beyaza doner */
        u32 col = RGBA(r, g, b, 255);
        int tile = flat_tile(EARTHCORE);
        sceGuEnable(GU_TEXTURE_2D);
        core_sprite(x, y, z, hs, gt * 1.1f, tile, col);
        core_sprite(x, y, z, hs, gt * 1.1f + 1.5708f, tile, col);
        sceGuDisable(GU_TEXTURE_2D);
    }
    baton = 1;
    sceGuEnable(GU_BLEND); sceGuDepthMask(GU_TRUE);
    if (in_view(x, y, z, 8.0f)) { /* hale: tazeyken turuncu, kuruyunca soluk; sarjda beyaz */
        float pulse = 0.5f + 0.5f * sinf(gt * (6.0f + 40.0f * ch));
        float a = hs * (1.25f + 1.8f * ch * pulse);
        box_alpha = (int)((1.0f - rot) * 70 + 22 + 90 * ch * pulse);
        ebox(x, y, z, a, a, a, gt * 0.9f, 255 - (int)(60 * rot) + (int)(60 * ch), 160 - (int)(70 * rot) + (int)(90 * ch), 60 + (int)(190 * ch));
    }
    if (eon.phase == 4) { /* isin: cekirdekten sana uzanir, kalinlasir */
        float tx = pl.x, ty = pl.y + 0.9f, tz = pl.z;
        float dx = tx - x, dy = ty - y, dz = tz - z, D = sqrtf(dx * dx + dy * dy + dz * dz) + 0.001f;
        float k = clampf(eon.t / 0.5f, 0, 1), len = (D - 1.5f) * k;
        float ux = dx / D, uy = dy / D, uz = dz / D;
        float w = 0.5f + 0.9f * clampf((eon.t - 0.5f) / 0.5f, 0, 1), pulse = 0.5f + 0.5f * sinf(gt * 60.0f);
        for (float L = 0.0f; L < len; L += 1.1f) {
            box_alpha = 130;
            ebox(x + ux * L, y + uy * L, z + uz * L, w, w, w, 0, 190 + (int)(40 * pulse), 90, 255);
            box_alpha = 255;
            ebox(x + ux * L, y + uy * L, z + uz * L, w * 0.45f, w * 0.45f, w * 0.45f, 0, 255, 245, 255);
        }
        if (k >= 1.0f) { box_alpha = 160; float e = 1.2f + 0.5f * pulse; ebox(x + ux * len, y + uy * len, z + uz * len, e, e, e, gt * 3.0f, 255, 220, 255); }
    }
    bat_flush(); box_alpha = 255;
    sceGuDepthMask(GU_FALSE); sceGuDisable(GU_BLEND);
    baton = 0;
    cam.far = sfar;
}
static void draw_fallers(void) {
    sceGuEnable(GU_TEXTURE_2D);
    for (int i = 0; i < MAXFALL; i++) {
        Fall *f = &fallers[i];
        if (!f->on || !in_view(f->x + .5f, f->y + .5f, f->z + .5f, 1.0f)) continue;
        box_id = f->id;
        box(f->x + .5f, f->y + .5f, f->z + .5f, .499f, .499f, .499f, 0, 255, 255, 255);
    }
    box_id = 0;
    sceGuDisable(GU_TEXTURE_2D);
}
/* ---- magara kapisi: kapsul bicimli aciklik, batan tas kapi, catlaklar, sarmasiklar, kara portal ---- */
static void slab(float x0, float y0, float z0, float x1, float y1, float z1, int r, int g, int b) {
    box((x0 + x1) * .5f, (y0 + y1) * .5f, (z0 + z1) * .5f, (x1 - x0) * .5f, (y1 - y0) * .5f, (z1 - z0) * .5f, 0, r, g, b);
}
/* z duzleminde (x0,y0)-(x1,y1) arasinda w kalinliginda serit */
static void ribbon(float x0, float y0, float x1, float y1, float z, float w, u32 col) {
    V3 *v = vbuf(6);
    float dx = x1 - x0, dy = y1 - y0, l = sqrtf(dx * dx + dy * dy) + 0.0001f;
    float nx = -dy / l * w * .5f, ny = dx / l * w * .5f;
    dx *= w * .3f / l; dy *= w * .3f / l; /* eklemler kapansin */
    x0 -= dx; y0 -= dy; x1 += dx; y1 += dy;
    float px[4] = {x0 + nx, x1 + nx, x1 - nx, x0 - nx}, py[4] = {y0 + ny, y1 + ny, y1 - ny, y0 - ny};
    static const int T[6] = {0, 1, 2, 0, 2, 3};
    for (int i = 0; i < 6; i++) { int k = T[i]; v[i].u = v[i].v = 0; v[i].c = col; v[i].x = px[k]; v[i].y = py[k]; v[i].z = z; }
    vdraw(v, 6);
}
static void path(float ox, float oy, float z, const float *p, int n, float w, u32 col) {
    for (int i = 0; i + 1 < n; i++) ribbon(ox + p[i * 2], oy + p[i * 2 + 1], ox + p[i * 2 + 2], oy + p[i * 2 + 3], z, w, col);
}
/* kapsulun h yuksekligindeki yari genisligi (aciklik 3 x 5) */
static float capsule_w(float h) {
    if (h < 0.6f) return 0.9f + sqrtf(fmaxf(0, 0.36f - (0.6f - h) * (0.6f - h)));
    if (h > 3.5f) return sqrtf(fmaxf(0, 2.25f - (h - 3.5f) * (h - 3.5f)));
    return 1.5f;
}
static void draw_cave(void) {
    if (!cave.on || cur_dim >= 2 || mtn) return;
    float cx = cave.x + 0.5f, fy = (float)cave.y, F = cave.z + 1.0f;
    if (!in_view(cx, fy + 4, F - 1.5f, 9.5f)) return;
    float dx = pl.x - cx, dz = pl.z - F;
    if (dx * dx + dz * dz > (cam.far + 8) * (cam.far + 8)) return;
    int dk = cur_dim, opening = !dk && cave.state == 1, closed = !dk && cave.state == 0;
    float gk = reborn ? 1.0f : ((!dk && gold_on) ? clampf(gold_t / 1.4f, 0, 1) : 0); /* portalin sararma orani (aydinlik dunya dogduktan sonra hep sari) */
    baton = 1;
    /* kara portal: sis uygulanmaz ki tam siyah gorunsun */
    if (dk || cave.state) {
        float pz = cave.z - 3 + 0.08f;
        sceGuDisable(GU_FOG);
        for (int i = 0; i < 20; i++) {
            float w = capsule_w(i * 0.25f + 0.125f);
            int gf = (int)(gk * (190 + 50 * sinf(gt * 7 + i * 0.6f))); /* sari parlama (gk = 0 iken tam siyah) */
            ribbon(cx - w, fy + i * 0.25f + 0.125f, cx + w, fy + i * 0.25f + 0.125f, pz, 0.26f, RGBA(gf, gf * 4 / 5, gf / 8, 255));
        }
        for (int i = 0; i < 34; i++) { /* yavasca donen mor kivilcimlar */
            float ph = i * 0.37f - gt * 0.22f;
            float rr = 0.12f + (ph - floorf(ph)) * 1.05f; /* 0.12 .. 1.17 */
            float a = i * 2.4f + gt * (0.5f + 0.5f / rr);
            float x = cx + cosf(a) * rr, y = fy + 2.45f + sinf(a) * rr * 1.75f;
            int c = (int)(40 + 110 * (1.2f - rr));
            ribbon(x, y, x - sinf(a) * 0.22f, y + cosf(a) * 0.38f, pz + 0.03f, 0.07f,
                   RGBA((int)lerp(c * 2 / 3, 255, gk), (int)lerp(c / 8, 215, gk), (int)lerp(c, 70, gk), 255));
        }
        if (!dk && gold_pop > 0) { /* portal patladi: kapinin onunde genisleyen sari sok dalgasi */
            float u = 1.0f - gold_pop / GOLD_POP_T, rad = 0.8f + u * 9.0f, br = 1.0f - u;
            for (int i = 0; i < 28; i++) {
                float a0 = i * (2 * PI / 28), a1 = (i + 1) * (2 * PI / 28);
                ribbon(cx + cosf(a0) * rad, fy + 2.45f + sinf(a0) * rad, cx + cosf(a1) * rad, fy + 2.45f + sinf(a1) * rad, F + 1.2f, 0.35f * (1.0f - 0.6f * u),
                       RGBA((int)(255 * br), (int)(215 * br), (int)(70 * br), 255));
            }
        }
        for (int side = -1; side <= 1; side += 2)
            for (int i = 0; i < 20; i++)
                ribbon(cx + side * capsule_w(i * 0.25f + 0.001f), fy + i * 0.25f, cx + side * capsule_w(i * 0.25f + 0.249f), fy + i * 0.25f + 0.25f,
                       pz + 0.05f, 0.1f, RGBA((int)lerp(70 + (int)(30 * sinf(gt * 3 + i)), 255, gk), (int)lerp(20, 205, gk), (int)lerp(110, 50, gk), 255));
        bat_flush();
        sceGuEnable(GU_FOG);
    }
    /* cerceve: aciklik koseleri kapsul bicimine yuvarlanir */
    bat_flush();
    sceGuEnable(GU_TEXTURE_2D); box_tile = T_FRAME;
    for (int i = 0; i < 20; i++) {
        float h = i * 0.25f, w = capsule_w(h + 0.125f);
        if (w > 1.47f) continue;
        slab(cx - 1.5f, fy + h, F - 0.5f, cx - w, fy + h + 0.25f, F - 0.02f, 215, 215, 220);
        slab(cx + w, fy + h, F - 0.5f, cx + 1.5f, fy + h + 0.25f, F - 0.02f, 215, 215, 220);
    }
    /* dikdortgen dis pervaz */
    slab(cx - 2.62f, fy, F - 0.05f, cx - 2.22f, fy + 5.8f, F + 0.16f, 190, 192, 200);
    slab(cx + 2.22f, fy, F - 0.05f, cx + 2.62f, fy + 5.8f, F + 0.16f, 190, 192, 200);
    slab(cx - 2.62f, fy + 5.8f, F - 0.05f, cx + 2.62f, fy + 6.2f, F + 0.18f, 205, 207, 214);
    box_tile = T_ROCK; /* kapi dibindeki kucuk taslar */
    box(cx - 2.75f, fy + 0.18f, F + 0.38f, 0.24f, 0.18f, 0.22f, 0.5f, 205, 205, 205);
    box(cx - 2.25f, fy + 0.10f, F + 0.55f, 0.13f, 0.10f, 0.14f, 1.1f, 175, 175, 175);
    box(cx + 2.6f, fy + 0.15f, F + 0.42f, 0.2f, 0.15f, 0.18f, 0.9f, 190, 190, 190);
    box(cx + 3.15f, fy + 0.08f, F + 0.3f, 0.1f, 0.08f, 0.11f, 0.2f, 160, 160, 160);
    bat_flush();
    box_tile = -1; sceGuDisable(GU_TEXTURE_2D);
    /* kapsul kenari: koyu dudak; elmas konunca camgobegi parlar */
    float glow = opening ? clampf(cave.t / 0.8f, 0, 1) * clampf((GATE_T - cave.t) / 1.0f, 0, 1) : 0;
    u32 lip = dk ? RGBA(34, 10, 52, 255) : RGBA((int)lerp(44, 90, glow), (int)lerp(46, 235, glow), (int)lerp(52, 235, glow), 255);
    if (gk > 0) lip = RGBA((int)lerp(44, 255, gk), (int)lerp(46, 215, gk), (int)lerp(52, 60, gk), 255); /* sararan portalin dudagi */
    for (int side = -1; side <= 1; side += 2)
        for (int i = 0; i < 20; i++)
            ribbon(cx + side * (capsule_w(i * 0.25f + 0.001f) + 0.07f), fy + i * 0.25f, cx + side * (capsule_w(i * 0.25f + 0.249f) + 0.07f), fy + i * 0.25f + 0.25f, F + 0.012f, 0.18f, lip);
    if (!dk && cave.state < 2) { /* tas kapi: elmas konduktan 1 sn sonra yere gomulur */
        float p = opening ? clampf((cave.t - 1.0f) / (GATE_T - 1.4f), 0, 1) : 0;
        float sink = sm(p) * 5.1f, jig = opening && p > 0 && p < 1 ? sinf(gt * 55) * 0.025f : 0;
        for (int i = 0; i < 20; i++) {
            float h = i * 0.25f, w = capsule_w(h + 0.125f) - 0.01f, y0 = fy + h - sink, y1 = y0 + 0.25f;
            if (y1 <= fy + 0.01f) continue;
            if (y0 < fy) y0 = fy;
            int s = 56 + ((i * 5) % 3) * 5;
            slab(cx - w + jig, y0, F - 0.45f, cx + w + jig, y1, F - 0.28f, s, s, s + 7);
            float iw = (h > 0.4f && h < 4.5f) ? w * 0.62f - (h > 3.6f ? (h - 3.6f) * 0.4f : 0) : 0;
            if (iw > 0.05f) { /* ortadaki karanlik oval */
                ribbon(cx - iw + jig, (y0 + y1) * .5f, cx + iw + jig, (y0 + y1) * .5f, F - 0.27f, y1 - y0, RGBA(13, 13, 17, 255));
                if (h > 0.9f && h < 3.8f) {
                    ribbon(cx - 0.24f + jig, y0, cx - 0.24f + jig, y1, F - 0.262f, 0.07f, RGBA(34, 36, 44, 255));
                    ribbon(cx + 0.26f + jig, y0, cx + 0.26f + jig, y1, F - 0.262f, 0.07f, RGBA(34, 36, 44, 255));
                }
            }
        }
    }
    /* catlaklar (cizimdeki gibi iki yanda dallanan) */
    static const float C1[] = {-2.7f,5.6f, -3.3f,5.1f, -3.1f,4.4f, -3.9f,3.9f, -3.7f,3.0f};
    static const float C2[] = {-3.3f,5.1f, -4.2f,5.5f, -4.6f,6.3f};
    static const float C3[] = {2.7f,5.9f, 3.5f,6.6f, 3.2f,7.4f, 4.0f,8.0f};
    static const float C4[] = {2.7f,3.9f, 3.6f,3.5f, 3.4f,2.8f, 4.5f,2.3f, 4.3f,1.5f};
    static const float C5[] = {3.6f,3.5f, 4.4f,4.2f, 5.2f,4.0f};
    static const float C6[] = {-3.1f,4.4f, -2.7f,3.6f, -3.0f,2.7f, -2.7f,1.9f};
    u32 ck = dk ? RGBA(0, 0, 0, 255) : RGBA(20, 20, 24, 255);
    path(cx, fy, F + 0.02f, C1, 5, 0.09f, ck); path(cx, fy, F + 0.02f, C2, 3, 0.06f, ck);
    path(cx, fy, F + 0.02f, C3, 4, 0.08f, ck); path(cx, fy, F + 0.02f, C4, 5, 0.09f, ck);
    path(cx, fy, F + 0.02f, C5, 3, 0.06f, ck); path(cx, fy, F + 0.02f, C6, 4, 0.07f, ck);
    static const float B1[] = {-5.4f,1.7f, -4.8f,1.2f, -5.0f,0.6f, -4.4f,0.1f};
    static const float B2[] = {-4.8f,1.2f, -4.1f,1.4f};
    path(cx, fy, F + 2.02f, B1, 4, 0.07f, ck); path(cx, fy, F + 2.02f, B2, 2, 0.05f, ck);
    /* ince sarmasiklar */
    static const float S1[] = {-3.0f,8.2f, -2.75f,7.1f, -3.15f,6.1f, -2.9f,5.0f, -3.05f,4.1f, -2.8f,3.1f};
    static const float S2[] = {-4.0f,7.4f, -3.6f,6.6f, -3.75f,5.8f};
    static const float S3[] = {2.9f,5.2f, 3.15f,4.4f, 2.95f,3.5f, 3.2f,2.6f};
    static const float S4[] = {-0.9f,7.3f, -0.4f,6.8f, -0.55f,6.25f};
    u32 vg = dk ? RGBA(96, 30, 140, 255) : RGBA(86, 168, 70, 255);
    const float *SS[4] = {S1, S2, S3, S4};
    static const int SN_[4] = {6, 3, 4, 3};
    for (int s = 0; s < 4; s++) {
        path(cx, fy, F + 0.05f + s * 0.003f, SS[s], SN_[s], 0.085f, vg);
        for (int i = 1; i < SN_[s]; i++) { /* yapraklar */
            float x = cx + SS[s][i * 2], y = fy + SS[s][i * 2 + 1], d = (i & 1) ? 0.26f : -0.26f;
            ribbon(x, y, x + d, y - 0.12f, F + 0.065f, 0.13f, vg);
        }
    }
    /* sagdaki kalin sarkan sarmasik ilmegi */
    static const float V1[] = {3.3f,9.2f, 3.1f,7.8f, 3.35f,6.5f, 3.95f,5.7f, 4.8f,5.75f, 5.45f,6.5f, 5.75f,7.7f, 5.5f,9.0f};
    static const float V2[] = {4.4f,5.7f, 4.05f,4.5f, 3.5f,3.3f, 3.45f,2.0f, 3.85f,1.15f, 4.55f,0.95f, 5.1f,1.55f, 5.15f,2.7f, 4.75f,3.8f, 4.1f,4.55f};
    u32 vd = dk ? RGBA(48, 10, 78, 255) : RGBA(50, 112, 40, 255), vl = dk ? RGBA(112, 40, 160, 255) : RGBA(88, 176, 64, 255);
    path(cx, fy, F + 0.20f, V1, 8, 0.52f, vd); path(cx, fy, F + 0.23f, V1, 8, 0.30f, vl);
    path(cx, fy, F + 0.26f, V2, 10, 0.44f, vd); path(cx, fy, F + 0.29f, V2, 10, 0.24f, vl);
    if (closed) { /* elmasin konacagi yer: yerde soluk parlayan kare */
        int c = (int)(150 + 80 * sinf(gt * 3));
        slab(cx - 0.26f, fy + 0.005f, cave.z + 4.24f, cx + 0.26f, fy + 0.025f, cave.z + 4.76f, c / 3, c, c);
    }
    if (opening && cave.t < 2.0f) { /* konan elmas yukselip soner */
        float k = cave.t / 2.0f, hs = 0.17f * (1 - k * k) + 0.02f;
        box(cx, fy + 0.35f + k * 0.9f, cave.z + 4.5f, hs, hs, hs, gt * 4, 110, 245, 240);
        box(cx, fy + 0.35f + k * 0.9f, cave.z + 4.5f, hs * .7f, hs * 1.5f, hs * .7f, -gt * 3, 200, 255, 255);
    }
    bat_flush();
    baton = 0;
}
static void draw_ptnt(void) {
    for (int i = 0; i < MAXPTNT; i++) {
        PTnt *p = &ptnts[i];
        if (!p->on || !in_view(p->e.x, p->e.y + 0.5f, p->e.z, 1.0f)) continue;
        int blink = ((int)(p->fuse * 5.0f)) & 1;
        float sc = 0.49f + (p->fuse < 1.0f ? (1.0f - p->fuse) * 0.04f : 0.0f);
        sceGuEnable(GU_TEXTURE_2D);
        box_id = TNT;
        box(p->e.x, p->e.y + 0.49f, p->e.z, sc, sc, sc, 0, 255, 255, 255);
        box_id = 0;
        sceGuDisable(GU_TEXTURE_2D);
        if (blink) {
            sceGuEnable(GU_BLEND); box_alpha = 170;
            box(p->e.x, p->e.y + 0.49f, p->e.z, sc + 0.01f, sc + 0.01f, sc + 0.01f, 0, 255, 255, 255);
            box_alpha = 255; sceGuDisable(GU_BLEND);
        }
    }
}
static void draw_particles(void) {
    sceGuEnable(GU_TEXTURE_2D);
    for (int i = 0; i < MAXPART; i++) {
        Part *p = &parts[i];
        if (!p->on || !in_view(p->x, p->y, p->z, 0.2f)) continue;
        box_id = p->id;
        box(p->x, p->y, p->z, 0.07f, 0.07f, 0.07f, p->life * 6, 255, 255, 255);
    }
    box_id = 0;
    sceGuDisable(GU_TEXTURE_2D);
}
/* gok cisimleri: dunya yonunu ekrana yansitir */
static void sky_dot(float x, float y, float z, int s, u32 col) {
    float d = x * cam.f[0] + y * cam.f[1] + z * cam.f[2];
    if (d < 0.2f || y < -0.05f) return;
    float h = (x * cam.r[0] + z * cam.r[2]) / (d * cam.th), v = (x * cam.u[0] + y * cam.u[1] + z * cam.u[2]) / (d * cam.tv);
    if (fabsf(h) > 1.1f || fabsf(v) > 1.1f) return;
    rect((int)(SCR_W / 2 * (1 + h)) - s, (int)(SCR_H / 2 * (1 - v)) - s, s * 2, s * 2, col);
}
static void draw_clouds(void) {
    int c = (int)(255 * (0.35f + 0.65f * dayf));
    for (int j = 0; j < 9; j++) for (int i = 0; i < 9; i++) {
        if (hf(i, 91, j) < 0.5f) continue;
        float x = -80.0f + fmodf(i * 32.0f + gt * 1.5f, 288.0f);
        float z = -80.0f + j * 32.0f;
        float cy = mtn && !cur_dim ? 53.0f : WY + 6.0f; /* dagda zirveler bulutlari deler */
        if (!in_view(x, cy, z, 20.0f)) continue;
        box(x, cy, z, 10 + hf(i, 92, j) * 6, 1.2f, 7 + hf(i, 93, j) * 6, 0, c, c, c);
    }
}
static void outline(int x, int y, int z) {
    float q[6];
    sel_box(gb(x, y, z), q);
    V3 *v = sceGuGetMemory(24 * sizeof(V3));
    static const int E[12][2] = {{0,1},{2,3},{4,5},{6,7},{0,2},{1,3},{4,6},{5,7},{0,4},{1,5},{2,6},{3,7}};
    int k = 0;
    for (int e = 0; e < 12; e++) for (int j = 0; j < 2; j++) {
        int i = E[e][j];
        v[k].u = v[k].v = 0;
        v[k].c = RGBA(0, 0, 0, 255);
        v[k].x = x + ((i & 1) ? q[3] + 0.003f : q[0] - 0.003f);
        v[k].y = y + ((i & 2) ? q[4] + 0.003f : q[1] - 0.003f);
        v[k].z = z + ((i & 4) ? q[5] + 0.003f : q[2] - 0.003f);
        k++;
    }
    sceGumDrawArray(GU_LINES, VT3, 24, 0, v);
}
/* ---------------- HUD ---------------- */
/* DIKKAT: 2D (TRANSFORM_2D) cizimde doku koordinatlari 0..1 degil PIKSEL (texel) cinsindendir */
static void sprite_uv(int x, int y, int w, int h, float u0, float v0, float u1, float v1, u32 col) {
    flush2d();
    V2T *m = (V2T *)sceGuGetMemory(2 * sizeof(V2T));
    m[0].u = u0; m[0].v = v0; m[0].c = col; m[0].x = x;     m[0].y = y;     m[0].z = 0; m[0].pad = 0;
    m[1].u = u1; m[1].v = v1; m[1].c = col; m[1].x = x + w; m[1].y = y + h; m[1].z = 0; m[1].pad = 0;
    sceGuEnable(GU_TEXTURE_2D);
    sceGuDrawArray(GU_SPRITES, GU_TEXTURE_32BITF | GU_COLOR_8888 | GU_VERTEX_16BIT | GU_TRANSFORM_2D, 2, 0, m);
    sceGuDisable(GU_TEXTURE_2D);
}
/* atlas karosu */
static void tspr(int x, int y, int w, int h, int tile, u32 col) {
    float u0 = (float)((tile & 7) * 16), v0 = (float)((tile >> 3) * 16);
    sprite_uv(x, y, w, h, u0, v0, u0 + 16, v0 + 16, col);
}
/* envanter ikonu */
static void icon(int x, int y, int s, u8 id) {
    if (!id || id >= NB) return;
    float u0 = (float)((icon_cell(id) % ICC) * 32), v0 = (float)((icon_cell(id) / ICC) * 32);
    bind_icons();
    sprite_uv(x, y, s, s, u0, v0, u0 + ICO, v0 + ICO, 0xFFFFFFFF);
    bind_atlas();
}
/* dondurulebilen dokulu dortgen (eldeki alet animasyonu icin) */
static void tquad(float cx, float cy, float w, float h, float ang, int tile, u32 col) {
    flush2d();
    V2T *m = (V2T *)sceGuGetMemory(6 * sizeof(V2T));
    float cs = cosf(ang), sn = sinf(ang), hx = w * 0.5f, hy = h * 0.5f;
    static const float QX[4] = {-1, 1, 1, -1}, QY[4] = {-1, -1, 1, 1}, QU[4] = {0, 1, 1, 0}, QV[4] = {0, 0, 1, 1};
    static const int T[6] = {0, 1, 2, 0, 2, 3};
    float u0 = (float)((tile & 7) * 16), v0 = (float)((tile >> 3) * 16);
    for (int t = 0; t < 6; t++) {
        int k = T[t];
        float x = QX[k] * hx, y = QY[k] * hy;
        m[t].u = u0 + QU[k] * 16; m[t].v = v0 + QV[k] * 16;
        m[t].c = col; m[t].x = (short)(cx + x * cs - y * sn); m[t].y = (short)(cy + x * sn + y * cs); m[t].z = 0; m[t].pad = 0;
    }
    sceGuEnable(GU_TEXTURE_2D);
    sceGuDrawArray(GU_TRIANGLES, GU_TEXTURE_32BITF | GU_COLOR_8888 | GU_VERTEX_16BIT | GU_TRANSFORM_2D, 6, 0, m);
    sceGuDisable(GU_TEXTURE_2D);
}

/* birinci sahis el: blok ve bos kol 3 boyutlu, alet ve esyalar kalinlik verilmis sprite */
/* kilic izi ve kombo gostergesi */
static void draw_slash(void) {
    if (inv[hot].id == BOW && bowT > 0) {
        int req = mode == 0 || count_item(REQARROW) > 0, full = req ? 5 : 1;
        float p = clampf(bowT / full, 0, 1);
        rect(SCR_W / 2 - 21, SCR_H / 2 + 14, 42, 4, RGBA(0, 0, 0, 130));
        rect(SCR_W / 2 - 20, SCR_H / 2 + 15, (int)(40 * p), 2, req ? RGBA(225, 80, 255, 255) : RGBA(255, 255, 255, 255));
        if (req && bowT >= 5.0f) { /* okun ucunda sarj: iceri akan kivilcimlar */
            int tx = SCR_W / 2 + 62, ty = SCR_H / 2 + 38;
            for (int k = 0; k < 14; k++) {
                float q = 1.0f - fmodf(gt * 2.2f + k * 0.0714f, 1.0f), a = k * 2.4f + gt * 4;
                int w = 2 + (int)((1 - q) * 3);
                rect(tx + (int)(cosf(a) * q * 34), ty + (int)(sinf(a) * q * 34), w, w, RGBA(240, 120 + k * 8, 255, 230));
            }
            int c = 8 + (int)(3 * sinf(gt * 20));
            rect(tx - c / 2, ty - c / 2, c, c, RGBA(255, 200, 255, 220));
            rect(tx - c, ty - 1, c * 2, 2, RGBA(255, 255, 255, 200)); rect(tx - 1, ty - c, 2, c * 2, RGBA(255, 255, 255, 200));
        }
    }
    if (inv[hot].id == BONESWORD && boneT > 0.05f) { /* kemik sarji */
        float p = clampf(boneT / BONE_CHARGE, 0, 1);
        rect(SCR_W / 2 - 21, SCR_H / 2 + 22, 42, 4, RGBA(0, 0, 0, 130));
        rect(SCR_W / 2 - 20, SCR_H / 2 + 23, (int)(40 * p), 2, p >= 1.0f ? RGBA(255, 255, 255, 255) : RGBA(215, 205, 175, 255));
    }
    if (tool_kind(inv[hot].id) != 3) return;
    for (int i = 0; i < 3; i++) {
        int on = i < cmb_step + (cmb_t >= 0 ? 1 : 0) && (cmb_t >= 0 || cmb_win > 0);
        rect(SCR_W / 2 - 17 + i * 12, SCR_H / 2 + 14, 9, 3, on ? (i == 2 ? RGBA(255, 120, 40, 255) : RGBA(255, 255, 255, 230)) : RGBA(0, 0, 0, 110));
    }
    /* bicagin gercek (3 boyutlu) yolunu izler: uctan ortaya dogru yelpaze, eskidikce solar */
    for (int i = 1; i < trl_n; i++) {
        SPose a = trl[i - 1], b = trl[i];
        float fade = 1.0f - clampf(trl_age[i] / 0.18f, 0, 1);
        float ax, ay, bx, by;
        if (!sw_proj(a, 21.0f, &ax, &ay) || !sw_proj(b, 21.0f, &bx, &by)) continue;
        float dx = bx - ax, dy = by - ay;
        int n = (int)(sqrtf(dx * dx + dy * dy) / 8.0f) + 1;
        if (n > 16) n = 16;
        for (int k = 0; k < n; k++) {
            SPose c = sp_lerp(a, b, (k + 0.5f) / n);
            for (int j = 0; j < 5; j++) {
                float f = 0.40f + 0.15f * j, qx, qy;
                if (!sw_proj(c, 21.0f * f, &qx, &qy)) continue;
                int sz = 3 + j, al = (int)(215 * fade * (0.20f + 0.80f * f * f));
                rect((int)qx - sz / 2, (int)qy - sz / 2, sz, sz, trl_heavy ? RGBA(255, 165, 70, al) : RGBA(228, 243, 255, al));
            }
        }
    }
}
/* kalinlikli prizma (alt ve ust yuzu farkli genislikte olabilir: sivrilen bicak icin). Koseler box() ile ayni sirada.
 * cf: on/arka yuz, cs: yan yuzler, ct: ust/alt yuz; l: aydinlik (0..255) */
static V3 *swv; static int swn;
static void sw_prism(const SwX *t, float xa0, float xb0, float xa1, float xb1, float y0, float y1,
                     float za0, float zb0, float za1, float zb1, const u8 *cf, const u8 *cs, const u8 *ct, int l) {
    if (swn + 36 > 36 * 48) return;
    float P[8][3];
    for (int i = 0; i < 8; i++) {
        int top = (i >> 1) & 1;
        float x = (i & 1) ? (top ? xb1 : xb0) : (top ? xa1 : xa0);
        float z = (i & 4) ? (top ? zb1 : zb0) : (top ? za1 : za0);
        sw_apply(t, x, top ? y1 : y0, z, P[i]);
    }
    static const float M[6] = {1.0f, 0.80f, 1.0f, 0.55f, 1.0f, 0.82f}; /* +x -x +y -y +z -z */
    const u8 *C[6] = {cs, cs, ct, ct, cf, cf};
    static const int T[6] = {0, 1, 2, 0, 2, 3};
    for (int f = 0; f < 6; f++) {
        int r = (int)(C[f][0] * M[f] * l / 255), g = (int)(C[f][1] * M[f] * l / 255), b = (int)(C[f][2] * M[f] * l / 255);
        u32 col = RGBA(r > 255 ? 255 : r, g > 255 ? 255 : g, b > 255 ? 255 : b, 255);
        for (int k = 0; k < 6; k++) {
            int i = BQ[f][T[k]];
            V3 *v = &swv[swn++];
            v->u = v->v = 0; v->c = col; v->x = P[i][0]; v->y = P[i][1]; v->z = P[i][2];
        }
    }
}
/* birinci sahis kilic: gercek 3 boyutlu model. Yerel eksen: y = bicak yonu, z = yuzun on tarafi; birim = "piksel" (1/16 kilic) */
static void draw_sword_hand(u8 hid, float bx, float by, float eq) {
    int tier = hid == BONESWORD ? 4 : tool_tier(hid);
    if (tier < 0 || tier > 4) tier = 0;
    const u8 *hl = SW_BL[tier][0], *li = SW_BL[tier][1], *mi = SW_BL[tier][2], *da = SW_BL[tier][3];
    const u8 *g0 = SW_GB[0], *g1 = SW_GB[1], *g2 = SW_GB[2], *g3 = SW_GB[3];
    SPose p = shp;
    float idle = (cmb_t < 0 && cmb_win <= 0 && swingP <= 0) ? 1.0f : 0.0f; /* yururken sallanma yalniz bostayken */
    p.x += bx * 5.0f * idle;
    p.y += by * 5.0f * idle + eq * 150.0f;
    p.a += eq * 0.7f + sinf(gt * 1.7f) * 0.012f * idle;
    p.pt += sinf(gt * 1.3f) * 0.01f * idle;
    if (hid == BONESWORD && boneT > 0) { float ch = clampf(boneT / BONE_CHARGE, 0, 1); p.x += sinf(gt * 60) * ch * 1.5f; p.pt -= ch * 0.2f; } /* sarj olurken titrer */
    int l = DARKDIM ? 170 : (int)(255 * (0.62f + 0.38f * dayf));
    SwX t; sw_setx(&t, p);
    flush2d();
    sceGuDepthMask(GU_FALSE);
    sceGuClear(GU_DEPTH_BUFFER_BIT);
    sceGuEnable(GU_DEPTH_TEST); sceGuDisable(GU_FOG); sceGuDisable(GU_BLEND); sceGuDisable(GU_TEXTURE_2D);
    sceGumMatrixMode(GU_PROJECTION); sceGumLoadIdentity();
    sceGumPerspective(60.0f, 16.0f / 9.0f, 0.1f, 20.0f);
    sceGumMatrixMode(GU_VIEW); sceGumLoadIdentity();
    sceGumMatrixMode(GU_MODEL); sceGumLoadIdentity();
    swv = sceGuGetMemory(36 * 48 * sizeof(V3)); swn = 0;
    const float F0 = 0.95f, F1 = 1.32f; /* on / arka plaka kalinligi */
    /* bicak: koyu cekirdek (kenar ve yan yuz) + uzerinde isik alan iki yarim plaka (sol parlak, sag acik) */
    sw_prism(&t, -2.3f, 2.3f, -1.55f, 1.55f, 4.0f, 17.0f, -1.0f, 1.0f, -1.0f, 1.0f, da, da, mi, l);
    sw_prism(&t, -1.55f, 1.55f, 0, 0, 17.0f, 21.2f, -1.0f, 1.0f, -0.3f, 0.3f, da, da, li, l);
    for (int sd = 0; sd < 2; sd++) {
        float za = sd ? -F1 : F0, zb = sd ? -F0 : F1, ta = sd ? -0.55f : 0.35f, tb = sd ? -0.35f : 0.55f;
        sw_prism(&t, -1.85f, 0.0f, -1.10f, 0.0f, 4.2f, 17.0f, za, zb, za, zb, hl, mi, hl, l);
        sw_prism(&t, 0.0f, 1.85f, 0.0f, 1.10f, 4.2f, 17.0f, za, zb, za, zb, li, mi, li, l);
        sw_prism(&t, -1.10f, 0.0f, 0.0f, 0.0f, 17.0f, 20.3f, za, zb, ta, tb, hl, mi, hl, l);
        sw_prism(&t, 0.0f, 1.10f, 0.0f, 0.0f, 17.0f, 20.3f, za, zb, ta, tb, li, mi, li, l);
    }
    /* kruvazor + uclari + mucevher */
    sw_prism(&t, -4.4f, 4.4f, -4.4f, 4.4f, 2.5f, 4.0f, -1.5f, 1.5f, -1.5f, 1.5f, g1, g3, g0, l);
    sw_prism(&t, -5.0f, -4.4f, -5.0f, -4.4f, 2.2f, 4.3f, -1.7f, 1.7f, -1.7f, 1.7f, g3, g3, g2, l);
    sw_prism(&t, 4.4f, 5.0f, 4.4f, 5.0f, 2.2f, 4.3f, -1.7f, 1.7f, -1.7f, 1.7f, g3, g3, g2, l);
    sw_prism(&t, -0.9f, 0.9f, -0.9f, 0.9f, 2.7f, 3.8f, 1.40f, 1.85f, 1.40f, 1.85f, hl, mi, hl, l);
    sw_prism(&t, -0.9f, 0.9f, -0.9f, 0.9f, 2.7f, 3.8f, -1.85f, -1.40f, -1.85f, -1.40f, hl, mi, hl, l);
    /* kabza (sarmal bantli) ve pomel */
    sw_prism(&t, -0.95f, 0.95f, -0.95f, 0.95f, -3.6f, 2.5f, -0.95f, 0.95f, -0.95f, 0.95f, g2, g3, g1, l);
    sw_prism(&t, -1.1f, 1.1f, -1.1f, 1.1f, -2.6f, -2.0f, -1.1f, 1.1f, -1.1f, 1.1f, g3, g3, g3, l);
    sw_prism(&t, -1.1f, 1.1f, -1.1f, 1.1f, -1.0f, -0.4f, -1.1f, 1.1f, -1.1f, 1.1f, g3, g3, g3, l);
    sw_prism(&t, -1.1f, 1.1f, -1.1f, 1.1f, 0.6f, 1.2f, -1.1f, 1.1f, -1.1f, 1.1f, g3, g3, g3, l);
    sw_prism(&t, -1.7f, 1.7f, -1.3f, 1.3f, -5.6f, -3.6f, -1.7f, 1.7f, -1.3f, 1.3f, g1, g3, g0, l);
    sceGumDrawArray(GU_TRIANGLES, VT3, swn, 0, swv);
    sceGuDisable(GU_DEPTH_TEST); sceGuEnable(GU_BLEND);
    sceGuDepthMask(GU_FALSE);
}
/* DONER BICAK: basili tutunca bicak cevrede degil ELDE doner; elden cikan bir zincirin ucunda kendi ekseninde doner */
static void spin_hand(int tile) {
    float ax = SCR_W - 62, ay = SCR_H + 4;                                   /* el: ekranin sag alti */
    float cx = SCR_W - 150 + sinf(gt * 9.0f) * 4.0f, cy = SCR_H - 96 + cosf(gt * 11.0f) * 3.0f; /* bicagin merkezi */
    const int N = 11;
    for (int i = 1; i < N; i++) { /* zincir halkalari: dik / yatik donusumlu, hafif sallanir */
        float f = (float)i / N;
        float x = ax + (cx - ax) * f + sinf(f * PI) * (7.0f + sinf(gt * 13.0f + i) * 2.0f), y = ay + (cy - ay) * f;
        int w = (i & 1) ? 5 : 9, h = (i & 1) ? 9 : 5, g = 150 + (i * 13) % 40;
        rect((int)x - w / 2 - 1, (int)y - h / 2 - 1, w + 2, h + 2, RGBA(28, 28, 32, 255));
        rect((int)x - w / 2, (int)y - h / 2, w, h, RGBA(g, g + 4, g + 14, 255));
    }
    rect((int)ax - 13, (int)ay - 20, 26, 24, RGBA(120, 82, 55, 255)); /* yumruk */
    rect((int)ax - 11, (int)ay - 18, 22, 20, RGBA(205, 152, 112, 255));
    for (int k = 4; k >= 0; k--) /* bicak: kendi ekseninde doner; arkadaki koyu katmanlar kalinlik verir */
        tquad(cx + k * 1.2f, cy - k * 0.5f, 90, 90, spinA, tile, k ? RGBA(110, 110, 110, 255) : 0xFFFFFFFF);
}
static void draw_hand(void) {
    if (devil_form && dmode) return; /* guc modunda esya gorunmez */
    float sw = sinf(swingP * PI), eq = equipT * equipT, bs = clampf(handSpd / 5.0f, 0, 1);
    float bx = sinf(bobT) * bs, by = fabsf(cosf(bobT)) * bs;
    u8 hid = inv[hot].id;
    float eat = eatT > 0 ? 1.0f : 0.0f;
    if (hid && tool_kind(hid) == 3) { draw_sword_hand(hid, bx, by, eq); return; }
    if (!hid || !flat_icon(hid)) {
        sceGuDepthMask(GU_FALSE);
        sceGuClear(GU_DEPTH_BUFFER_BIT);
        sceGuEnable(GU_DEPTH_TEST); sceGuDisable(GU_FOG); sceGuDisable(GU_BLEND);
        sceGumMatrixMode(GU_PROJECTION); sceGumLoadIdentity();
        sceGumPerspective(60.0f, 16.0f / 9.0f, 0.1f, 20.0f);
        sceGumMatrixMode(GU_VIEW); sceGumLoadIdentity();
        sceGumMatrixMode(GU_MODEL); sceGumLoadIdentity();
        int l = DARKDIM ? (hid == GLOW ? 255 : 150) : (int)(255 * (0.55f + 0.45f * dayf));
        if (hid) {
            ScePspFVector3 p = {0.62f + bx * 0.025f - sw * 0.28f, -0.40f - by * 0.025f - eq * 0.6f + sw * 0.08f, -1.15f - sw * 0.2f};
            sceGumTranslate(&p);
            sceGumRotateX(0.28f - sw * 0.9f);
            sceGumRotateY(0.72f + sw * 0.5f);
            sceGuEnable(GU_TEXTURE_2D);
            box_id = hid;
            box(0, 0, 0, 0.165f, 0.165f, 0.165f, 0, l, l, l);
            box_id = 0;
            sceGuDisable(GU_TEXTURE_2D);
        } else {
            ScePspFVector3 p = {0.70f + bx * 0.03f - sw * 0.32f, -0.55f - by * 0.03f - eq * 0.6f + sw * 0.18f, -1.0f - sw * 0.15f};
            sceGumTranslate(&p);
            sceGumRotateX(0.55f - sw * 0.7f);
            sceGumRotateY(0.45f + sw * 0.4f);
            box(0, 0, -0.08f, 0.11f, 0.11f, 0.32f, 0, 205 * l / 255, 152 * l / 255, 112 * l / 255);
            box(0, 0, 0.36f, 0.115f, 0.115f, 0.14f, 0, 176 * l / 255, 80 * l / 255, 52 * l / 255);
        }
        sceGuDisable(GU_DEPTH_TEST); sceGuEnable(GU_BLEND);
        sceGuDepthMask(GU_FALSE);
    } else {
        int tile = flat_tile(hid);
        float px = SCR_W - 128 + bx * 4 - sw * 54 - eat * 90, py = SCR_H - 30 + by * 4 + eq * 90 - sw * 8 + eat * sinf(gt * 22) * 6;
        float ang = -0.12f - sw * 1.1f - eat * 0.5f, cs = cosf(ang), sn = sinf(ang);
        if (hid == BOW && bowT > 0) { /* yayi gerer: ortaya cekilir, tam gerilince titrer */
            float p = sm(clampf(bowT, 0, 1)), j = bowT >= 1.0f ? sinf(gt * 45) * (bowT >= 5.0f ? 3.0f : 1.0f) : 0;
            px = SCR_W - 128 - 85 * p + j; py = SCR_H - 30 - 18 * p; ang = -0.12f - 0.5f * p;
            cs = cosf(ang); sn = sinf(ang);
        }
        if (hid == SPINNER && spinning) { spin_hand(tile); return; }
        for (int k = 4; k >= 0; k--) { /* arkadaki koyu katmanlar kalinlik hissi verir */
            float ox = 40 + k * 1.6f, oy = -42 - k * 0.6f;
            u32 c = k ? RGBA(110, 110, 110, 255) : 0xFFFFFFFF;
            tquad(px + ox * cs - oy * sn, py + ox * sn + oy * cs, 96, 96, ang, tile, c);
        }
    }
}

#define SLOT_HOT 28
static void frame_box(int x, int y, int w, int h, int t, u32 c) {
    rect(x, y, w, t, c); rect(x, y + h - t, w, t, c);
    rect(x, y + t, t, h - 2 * t, c); rect(x + w - t, y + t, t, h - 2 * t, c);
}
static void slot_draw(int x, int y, int s, Slot *sl, int selected, int held) {
    rect(x, y, s, s, RGBA(40, 40, 44, 190));
    rect(x, y, s, 1, RGBA(15, 15, 18, 230)); rect(x, y, 1, s, RGBA(15, 15, 18, 230));
    rect(x, y + s - 1, s, 1, RGBA(170, 170, 180, 200)); rect(x + s - 1, y, 1, s, RGBA(170, 170, 180, 200));
    if (held) rect(x, y, s, s, RGBA(255, 200, 0, 120));
    if (sl->id) {
        icon(x + (s - ICO) / 2, y + (s - ICO) / 2, ICO, sl->id);
        int mxd = max_dur(sl->id);
        if (mxd && sl->d > 0) { /* dayaniklilik cubugu */
            float fr = (float)(mxd - sl->d) / mxd;
            u32 dc = fr > 0.5f ? RGBA(80, 230, 60, 255) : (fr > 0.25f ? RGBA(230, 200, 40, 255) : RGBA(230, 60, 40, 255));
            rect(x + 3, y + s - 5, s - 6, 2, RGBA(0, 0, 0, 255));
            rect(x + 3, y + s - 5, (int)((s - 6) * fr), 2, dc);
        }
        if (sl->n > 1 && !(mode == 0 && sl->n == 64)) {
            char b[8]; snprintf(b, sizeof(b), "%d", sl->n);
            ptext(x + s - 4 * (int)strlen(b) - 2, y + s - 7, 1, 0xFFFFFFFF, b);
        }
    }
    if (selected) frame_box(x - 2, y - 2, s + 4, s + 4, 2, 0xFFFFFFFF);
}
/* 7x7 piksel simge; half: yalnizca sol yari */
static void glyph7(int x, int y, const u8 *rows, u32 col, int half) {
    for (int r = 0; r < 7; r++)
        for (int k = 0; k < (half ? 4 : 7); k++)
            if (rows[r] & (64 >> k)) rect(x + k, y + r, 1, 1, col);
}
static void draw_hud(float fps) {
    static const u8 HEART[7] = {0x36, 0x7F, 0x7F, 0x7F, 0x3E, 0x1C, 0x08};
    static const u8 MEAT[7]  = {0x0E, 0x1F, 0x1F, 0x1F, 0x3E, 0x60, 0x60};
    static const u8 BUB[7]   = {0x1C, 0x22, 0x49, 0x41, 0x41, 0x22, 0x1C};
    if (state == ST_PLAY && hint) ctext(SCR_W / 2, SCR_H / 2 + 30, 2, 0xFFFFFFFF, hint);
    if (state == ST_PLAY && mobTag) ctext(SCR_W / 2, SCR_H / 2 - 34, 2, 0xFF5555FF, mobTag);
    if (state == ST_PLAY) {
        draw_slash();
        if (devil_form) {
            if (biteT > 0) { /* kapanan disler */
                int h = (int)(70 * sinf(clampf(biteT / 0.35f, 0, 1) * PI));
                for (int x = 0; x < SCR_W; x += 40)
                    for (int k = 0; k < 4; k++) {
                        rect(x + k * 5, k * h / 4, 40 - k * 10, h / 4 + 1, RGBA(235, 225, 210, 240));
                        rect(x + 20 + k * 5, SCR_H - (k + 1) * h / 4, 40 - k * 10, h / 4 + 1, RGBA(235, 225, 210, 240));
                    }
            }
            if (dashChg > 0) { /* sarj cubugu + titreyen kenar */
                float cp = clampf(dashChg, 0, 1);
                int v = (int)(14 * cp * (0.7f + 0.3f * sinf(gt * 40)));
                rect(0, 0, SCR_W, v, RGBA(150, 20, 180, 110)); rect(0, SCR_H - v, SCR_W, v, RGBA(150, 20, 180, 110));
                rect(0, 0, v, SCR_H, RGBA(150, 20, 180, 110)); rect(SCR_W - v, 0, v, SCR_H, RGBA(150, 20, 180, 110));
                rect(SCR_W / 2 - 40, SCR_H / 2 + 22, (int)(80 * dashChg), 4, RGBA(240, 80, 255, 255));
            }
            if (dmode) {
                ctext(SCR_W / 2, SCR_H - 52, 1, RGBA(235, 110, 255, 255), "R: EL FIRLAT  L: YERE VUR  SAG: YUT");
                rect(SCR_W / 2 - 62, SCR_H - 41, dpCdL > 0 ? (int)(124 * (1 - dpCdL / 1.8f)) : 124, 2, RGBA(200, 60, 230, 255));
            } else ctext(SCR_W / 2, SCR_H - 52, 1, RGBA(200, 200, 200, 180), "YUKARI: GUCLER");
        }
        map_hud();
        rect(SCR_W / 2 - 6, SCR_H / 2 - 1, 12, 2, RGBA(255, 255, 255, 200));
        rect(SCR_W / 2 - 1, SCR_H / 2 - 6, 2, 5, RGBA(255, 255, 255, 200));
        rect(SCR_W / 2 - 1, SCR_H / 2 + 1, 2, 5, RGBA(255, 255, 255, 200));
    }
    int hx = (SCR_W - 9 * SLOT_HOT) / 2, hy = SCR_H - SLOT_HOT - 3, hw = 9 * SLOT_HOT;
    for (int i = 0; i < 9; i++) slot_draw(hx + i * SLOT_HOT, hy, SLOT_HOT, &inv[i], 0, 0);
    frame_box(hx + hot * SLOT_HOT - 2, hy - 2, SLOT_HOT + 4, SLOT_HOT + 4, 2, 0xFFFFFFFF);
    if (nameT > 0 && inv[hot].id) ctext(SCR_W / 2, hy - 20 - (mode == 1 ? 12 : 0), 2, 0xFFFFFFFF, BI[inv[hot].id].n);
    if (mode == 1) {
        for (int i = 0; i < 10; i++) {
            int x = hx + i * 9, y = hy - 11;
            glyph7(x, y, HEART, RGBA(55, 8, 8, 230), 0);
            if (hp >= i * 2 + 2) glyph7(x, y, HEART, RGBA(230, 35, 35, 255), 0);
            else if (hp >= i * 2 + 1) glyph7(x, y, HEART, RGBA(230, 35, 35, 255), 1);
        }
        for (int i = 0; i < 10; i++) { /* aclik */
            int x = hx + hw - 8 - i * 9, y = hy - 11;
            glyph7(x, y, MEAT, RGBA(48, 30, 14, 230), 0);
            if (food >= i * 2 + 2) glyph7(x, y, MEAT, RGBA(212, 128, 46, 255), 0);
            else if (food >= i * 2 + 1) glyph7(x, y, MEAT, RGBA(212, 128, 46, 255), 1);
        }
        if (headW || airt < 10)
            for (int i = 0; i < (int)ceilf(airt); i++) glyph7(hx + hw - 8 - i * 9, hy - 20, BUB, RGBA(150, 200, 255, 240), 0);
    }
    if (brk_p > 0 && brk_x >= 0) {
        float need = break_time(gb(brk_x, brk_y, brk_z));
        if (need > 0) { rect(SCR_W / 2 - 20, SCR_H / 2 + 14, 40, 3, RGBA(0, 0, 0, 160)); rect(SCR_W / 2 - 20, SCR_H / 2 + 14, (int)(40 * clampf(brk_p / need, 0, 1)), 3, 0xFF00FF00); }
    }
    if (eatT > 0) { rect(SCR_W / 2 - 20, SCR_H / 2 + 22, 40, 3, RGBA(0, 0, 0, 160)); rect(SCR_W / 2 - 20, SCR_H / 2 + 22, (int)(40 * clampf(eatT / 1.6f, 0, 1)), 3, 0xFF33AAFF); }
    char b[96];
    int hh = (int)(dayT * 24 + 6) % 24, mm = (int)(dayT * 24 * 60) % 60;
    snprintf(b, sizeof(b), "X%d Y%d Z%d  %02d:%02d  FPS %d", (int)pl.x, (int)pl.y, (int)pl.z, hh, mm, (int)(fps + 0.5f));
    ptext(4, 4, 1, 0xFFFFFFFF, b);
    if (fb_near && fbs.state == FS_IDLE) { rect(SCR_W / 2 - 78, 38, 156, 32, RGBA(0, 0, 0, 160)); ctext(SCR_W / 2, 43, 1, RGBA(255, 215, 0, 255), "KITAP"); ctext(SCR_W / 2, 54, 2, 0xFFFFFFFF, "KURUCU BABA"); }
    if (net_on) { char nb[32]; snprintf(nb, sizeof(nb), "LAN: %d OYUNCU", net_count()); ptext(SCR_W - 4 * (int)strlen(nb) - 4, 4, 1, 0xFF66FFFF, nb); }
    ptext(4, 12, 1, 0xFFAAFFAA, mode == 0 ? (flying ? "YARATICI - UCUYOR" : "YARATICI") : (flying ? "HAYATTA KALMA - UCUYOR" : "HAYATTA KALMA"));
    if (cur_dim == 4) ptext(4, 28, 1, 0xFF40DDFF, "COL DUNYASI");
    else if (cur_dim) ptext(4, 28, 1, cur_dim == 2 ? 0xFF3366FF : (cur_dim == 3 ? 0xFFFF66CC : (LIGHTW ? 0xFF40DDFF : 0xFFDD77BB)), cur_dim == 2 ? "ZIGHER BOYUTU" : (cur_dim == 3 ? "VOID" : (LIGHTW ? "AYDINLIK DUNYA" : "KARANLIK DUNYA")));
    if (showInfo) {
        int loaded = 0;
        for (int i = 0; i < NSEC; i++) loaded += sec[i].mem != NULL;
        snprintf(b, sizeof(b), "BOLUM: CIZILEN %d  BELLEKTE %d/%d  MESH %d KB", drawnSecs, loaded, NSEC, mesh_bytes / 1024);
        ptext(4, 20, 1, 0xFF66FFFF, b);
    }
    if (msgT > 0) ctext(SCR_W / 2, 40, 2, 0xFF55FFFF, msg);
}

enum { MN_RESUME, MN_MODE, MN_TIME, MN_DIST, MN_LOOK, MN_AUTOJUMP, MN_SOUND, MN_INFO, MN_HELP, MN_SAVE, MN_LOAD, MN_NEW, MN_QUIT, MN_COUNT };
static const char *MENU_N[MN_COUNT] = {"DEVAM ET", "OYUN MODU", "ZAMAN", "GORUS MESAFESI", "BAKIS HIZI",
    "OTOMATIK ZIPLA", "SES SEVIYESI", "BILGI GOSTERGESI", "KONTROLLER", "DUNYAYI KAYDET", "DUNYAYI YUKLE", "YENI DUNYA", "OYUNDAN CIK"};
static void draw_boss_hud(void) {
    if (cur_dim != 1 || !boss.on || boss.dead || boss.state < BS_ROAR) return;
    float f = clampf(boss.hp / BOSS_HP, 0, 1);
    int w = 220, x = (SCR_W - w) / 2, y = 16;
    ctext(SCR_W / 2, 4, 1, 0xFFFFFFFF, "KARA SHEERHA");
    rect(x - 2, y - 2, w + 4, 10, RGBA(0, 0, 0, 200));
    rect(x, y, w, 6, RGBA(60, 10, 10, 255));
    rect(x, y, (int)(w * f), 6, boss.phase2 ? RGBA(255, 110, 20, 255) : RGBA(220, 40, 30, 255));
    rect(x + w / 2, y - 2, 1, 10, RGBA(255, 255, 255, 120)); /* ikinci evre cizgisi */
}
static void draw_eon_hud(void) {
    if (cur_dim == 3 && eon.phase == 1) { /* zaman hizlanir: renk dalgalari ve yil sayaci */
        float u = clampf(eon.t / EON_WARP_T, 0, 1);
        float w = 0.5f + 0.5f * sinf(gt * (4.0f + 22.0f * u));
        rect(0, 0, SCR_W, SCR_H, RGBA(90 + (int)(120 * w), 30, 150 + (int)(90 * (1 - w)), (int)(26 + 70 * u * w)));
        char b[32];
        snprintf(b, sizeof(b), "YIL: %d", (int)eon.year);
        ctext(SCR_W / 2, 112, 4, 0xFFFFFFFF, b);
        ctext(SCR_W / 2, 150, 1, RGBA(230, 190, 255, 255), "ZAMAN HIZLANIYOR");
    }
    if (cur_dim == 3 && eon.phase == 2) { /* cekirdek curur: solgun kahverengi ton, yillar akmaya devam eder */
        rect(0, 0, SCR_W, SCR_H, RGBA(70, 50, 20, (int)(10 + 40 * eon.rot)));
        char b[32];
        snprintf(b, sizeof(b), "YIL: %d", (int)eon.year);
        ctext(SCR_W / 2, 18, 3, 0xFFFFFFFF, b);
        ctext(SCR_W / 2, 46, 1, RGBA(215, 190, 140, 255), "CEKIRDEK CURUYOR...");
        int bw = 120, bx = (SCR_W - bw) / 2;
        rect(bx - 1, 60, bw + 2, 6, RGBA(0, 0, 0, 170));
        rect(bx, 61, (int)(bw * eon.rot), 4, RGBA(200 - (int)(80 * eon.rot), 150 - (int)(60 * eon.rot), 60, 255));
    }
    if (cur_dim == 3 && eon.phase == 3) { /* kuruyan cekirdek isin icin sarj olur: kenarlar titrer */
        float c = clampf(eon.t / EON_CHARGE_T, 0, 1);
        int v = (int)(6 + 30 * c * (0.5f + 0.5f * sinf(gt * 40.0f)));
        rect(0, 0, SCR_W, v, RGBA(210, 170, 255, 90)); rect(0, SCR_H - v, SCR_W, v, RGBA(210, 170, 255, 90));
        rect(0, 0, v, SCR_H, RGBA(210, 170, 255, 90)); rect(SCR_W - v, 0, v, SCR_H, RGBA(210, 170, 255, 90));
        ctext(SCR_W / 2, 46, 1, RGBA(230, 210, 255, 255), "CEKIRDEK KURUDU");
    }
}
/* oyun sonu: isin carpar, Kara Seytan olursun, ekran kararir */
static void draw_crack(float x, float y, float a, float len, int seed_, int w) { /* kirik cizgi */
    for (int s = 0; s * 9 < len; s++) {
        float j = a + (float)((int)(((u32)(seed_ * 31 + s) * 2654435761u) >> 28) - 8) * 0.07f;
        for (int k = 0; k < 5; k++) {
            x += cosf(j) * 1.8f; y += sinf(j) * 1.8f;
            if (x < -4 || y < -4 || x > SCR_W || y > SCR_H) return;
            rect((int)x, (int)y, w, w, RGBA(225, 215, 240, 235));
        }
    }
}
static void draw_shatter(void) { /* ekran parcalari yere duser, arkada oyun gorunur */
    float t = shatterT;
    for (int r = 0; r < 5; r++)
        for (int c = 0; c < 8; c++) {
            u32 h = (u32)(r * 8 + c + 3) * 2654435761u;
            float d = (4 - r) * 0.09f + (h >> 28) * 0.02f, q = t > d ? t - d : 0;
            int x = c * 60 + (int)(((int)(h >> 24 & 15) - 8) * q * 14), y = r * 55 + (int)(520.0f * q * q);
            if (y > SCR_H) continue;
            for (int k = 0; k < 5; k++) { /* kenari girintili parca */
                int off = (int)((h >> (k * 3)) & 7) - 3;
                rect(x + off, y + k * 11, 60 - off - (int)((h >> (k * 4 + 2)) & 3), 11, RGBA(6, 0, 10, 255));
            }
            if (q > 0) rect(x, y, 56, 1, RGBA(200, 190, 230, 200));
        }
    int y1 = 84 + (int)(430 * (t > 0.15f ? (t - 0.15f) * (t - 0.15f) : 0)), y2 = 124 + (int)(600 * (t > 0.05f ? (t - 0.05f) * (t - 0.05f) : 0));
    if (y1 < SCR_H) ctext(SCR_W / 2 - (int)(t * 40), y1, 3, RGBA(230, 50, 50, 255), "KARA SEYTAN OLDUN");
    if (y2 < SCR_H) ctext(SCR_W / 2 + (int)(t * 30), y2, 5, 0xFFFFFFFF, "OYUN BITTI");
}
static void draw_end(void) {
    if (shatterT >= 0) { draw_shatter(); return; }
    float wf = 1.0f - clampf(end_t / 1.2f, 0, 1), bk = clampf((end_t - 1.0f) / 2.5f, 0, 1);
    if (wf > 0) rect(0, 0, SCR_W, SCR_H, RGBA(255, 255, 255, (int)(255 * wf)));
    rect(0, 0, SCR_W, SCR_H, RGBA(0, 0, 0, (int)(255 * bk)));
    int v = (int)(40 * clampf(end_t / 1.5f, 0, 1));
    rect(0, 0, SCR_W, v, RGBA(0, 0, 0, 200)); rect(0, SCR_H - v, SCR_W, v, RGBA(0, 0, 0, 200));
    if (end_t > 3.2f) ctext(SCR_W / 2, 84, 3, RGBA(230, 50, 50, 255), "KARA SEYTAN OLDUN");
    int jx = crackShk > 0 ? (int)(sinf(gt * 90) * 6 * crackShk) : 0;
    if (end_t > 4.4f) ctext(SCR_W / 2 + jx, 124, 5, 0xFFFFFFFF, "OYUN BITTI");
    if (end_t > 6.0f && !crackN) ctext(SCR_W / 2, 190, 2, RGBA(200, 200, 200, 255), "O: ANA MENU");
    if (crackN) { /* her basista catlaklar uzar ve cogalir */
        float p = (float)crackN / CRACK_N;
        int n = 3 + crackN / 2;
        for (int i = 0; i < n; i++) {
            float a = i * 2.39996f, len = 20 + 300 * p * p + 40 * p;
            draw_crack(240 + jx, 136, a, len, i, p > 0.6f ? 2 : 1);
            if (crackN > 6) draw_crack(240 + cosf(a) * len * 0.35f, 136 + sinf(a) * len * 0.35f, a + 1.3f, len * 0.45f, i + 50, 1);
        }
    }
}
static void draw_devil_hud(void) {
    if (cur_dim != 3 || !dev.on || dev.dead || dev.rise < 0.95f) return;
    float f = clampf(dev.hp / DEVIL_HP, 0, 1);
    int w = 240, x = (SCR_W - w) / 2, y = 16;
    ctext(SCR_W / 2, 4, 1, 0xFFFFFFFF, "KARA SEYTAN");
    rect(x - 2, y - 2, w + 4, 10, RGBA(0, 0, 0, 200));
    rect(x, y, w, 6, RGBA(50, 8, 30, 255));
    rect(x, y, (int)(w * f), 6, dev.phase2 ? RGBA(255, 90, 20, 255) : RGBA(190, 30, 150, 255));
    rect(x + w / 2, y - 2, 1, 10, RGBA(255, 255, 255, 120)); /* ikinci evre cizgisi */
}
/* ekran efektleri: hucumda kenar karartma ve hiz cizgileri, agizda tutulunca sindirim goruntusu */
static void draw_devil_screen(void) {
    if (cur_dim != 3 || !dev.on || dev.dead) return;
    if (dev.hs == HS_CHARGE || dev.hs == HS_FLY) {
        float k = dev.hs == HS_FLY ? 1.0f : clampf(dev.ht / HEAD_CHARGE_T, 0, 1) * 0.5f;
        int v = (int)(26 * k);
        rect(0, 0, SCR_W, v, RGBA(20, 0, 16, 120)); rect(0, SCR_H - v, SCR_W, v, RGBA(20, 0, 16, 120));
        rect(0, 0, v, SCR_H, RGBA(20, 0, 16, 120)); rect(SCR_W - v, 0, v, SCR_H, RGBA(20, 0, 16, 120));
        if (dev.hs == HS_FLY)
            for (int i = 0; i < 12; i++) {
                u32 hv = hsh(i, (int)(gt * 40.0f), 3);
                int y = (int)(hv % SCR_H), l = 20 + (int)((hv >> 8) % 70);
                rect(0, y, l, 1, RGBA(255, 255, 255, 45)); rect(SCR_W - l, y, l, 1, RGBA(255, 255, 255, 45));
            }
    }
    if (dev.hs == HS_GRAB) {
        float pr = clampf(dev.gtm / GRAB_DIGEST_T, 0, 1), pu = 0.5f + 0.5f * sinf(gt * 6.0f);
        int v = 30 + (int)(50 * pu), ah = (int)(SCR_H * 0.10f + SCR_H * 0.45f * pr);
        rect(0, 0, SCR_W, SCR_H, RGBA(70, 8, 30, 70 + (int)(60 * pr)));
        rect(0, SCR_H - ah, SCR_W, ah, RGBA(80, 170, 50, 60 + (int)(50 * pr)));
        rect(0, 0, SCR_W, v, RGBA(10, 0, 10, 150)); rect(0, SCR_H - v, SCR_W, v, RGBA(10, 0, 10, 150));
        rect(0, 0, v, SCR_H, RGBA(10, 0, 10, 150)); rect(SCR_W - v, 0, v, SCR_H, RGBA(10, 0, 10, 150));
        int w = 120, x = (SCR_W - w) / 2, y = SCR_H / 2 + 44; /* kurtulma cubugu (yazi yok) */
        rect(x - 1, y - 1, w + 2, 7, RGBA(0, 0, 0, 180));
        rect(x, y, (int)(w * clampf((float)dev.gp / GRAB_NEED, 0, 1)), 5, RGBA(255, 255, 255, 230));
    }
}
static void draw_menu(void) {
    rect(0, 0, SCR_W, SCR_H, RGBA(0, 0, 0, 160));
    logo(SCR_W / 2, 8, 3, 0xFF55FF55);
    for (int i = 0; i < MN_COUNT; i++) {
        int y = 34 + i * 17;
        char b[64];
        const char *tt = MENU_N[i];
        if (i == MN_MODE) snprintf(b, sizeof(b), "%s: %s", tt, mode ? "HAYATTA KALMA" : "YARATICI");
        else if (i == MN_TIME) snprintf(b, sizeof(b), "%s: %s", tt, timeMode == 0 ? "DONGU" : (timeMode == 1 ? "GUNDUZ" : "GECE"));
        else if (i == MN_DIST) snprintf(b, sizeof(b), "%s: < %d >", tt, rdist);
        else if (i == MN_LOOK) snprintf(b, sizeof(b), "%s: < %d >", tt, lookSens);
        else if (i == MN_AUTOJUMP) snprintf(b, sizeof(b), "%s: %s", tt, autoJump ? "ACIK" : "KAPALI");
        else if (i == MN_SOUND) snprintf(b, sizeof(b), "%s: < %d >", tt, sndVol);
        else if (i == MN_INFO) snprintf(b, sizeof(b), "%s: %s", tt, showInfo ? "ACIK" : "KAPALI");
        else snprintf(b, sizeof(b), "%s", tt);
        if (i == menuSel) rect(SCR_W / 2 - 130, y - 3, 260, 16, RGBA(255, 255, 255, 60));
        ctext(SCR_W / 2, y, 2, i == menuSel ? 0xFF55FFFF : 0xFFFFFFFF, b);
    }
    ctext(SCR_W / 2, SCR_H - 9, 1, 0xFFAAAAAA, "D-PAD: SEC   X: ONAY   O: GERI");
}
static void draw_help(void) {
    rect(0, 0, SCR_W, SCR_H, RGBA(0, 0, 0, 215));
    ctext(SCR_W / 2, 10, 2, 0xFF55FF55, "KONTROLLER");
    static const char *L[] = {
        "ANALOG: YURU    ILERI 2 KEZ: KOS", "UCGEN / X: YUKARI / ASAGI BAK", "KARE / DAIRE: SOLA / SAGA BAK",
        "START: ZIPLA (CIFT BAS: UCUS)", "SELECT 2 KEZ: MENU", "SELECT + KARE: ESYA AT",
        "SELECT + UCGEN: ENVANTER", "L: KOY / YE / ETKILESIM", "R: KIR / SALDIR",
        "D-PAD SOL/SAG: HOTBAR", "D-PAD YUKARI: KOSU    ASAGI: COMEL AC/KAPA",
        "L: MASA / OCAK / YATAK / SANDIK / KAPI (COMELIRKEN KOYAR)",
        "TARIM: CAPA ILE TARLA AC, TOHUM / HAVUC EK, YAKINA SU KOY",
        "UZUN CIMDEN TOHUM CIKAR.  3 BUGDAY = EKMEK",
        "KOVA: SU AL / DOK",
        "IPUCU: DOGMA NOKTASI YAKININDA HARABELER VAR..."
    };
    for (int i = 0; i < 16; i++) ptext(30, 30 + i * 13, 1, 0xFFFFFFFF, L[i]);
    ctext(SCR_W / 2, SCR_H - 12, 1, 0xFFAAAAAA, "GERI: X VEYA O");
}

#define PAL_COLS 16   /* yaratici paleti: kucuk kutular, ekrana sigmayan satirlar kaydirilir */
#define PAL_S 24      /* kutu boyu */
#define PAL_P 26      /* kutu araligi */
#define PAL_VROWS 6   /* ayni anda gorunen satir */
#define REC_ROWS 6
static void rec_part(int x, int y, u8 id, int n, int ok) {
    Slot sl = {id, 1, 0};
    slot_draw(x, y, 28, &sl, 0, 0);
    char b[8]; snprintf(b, sizeof(b), "%d", n);
    ptext(x + 32, y + 9, 2, ok ? 0xFFFFFFFF : 0xFF6666FF, b);
}
static void draw_recipes(int station) {
    char b[96];
    int r0 = recCur - REC_ROWS / 2;
    if (r0 > nrl - REC_ROWS) r0 = nrl - REC_ROWS;
    if (r0 < 0) r0 = 0;
    int bench = station == 1 || st_ok(1), furn = station == 2 || st_ok(2), free_ = mode == 0;
    for (int i = r0; i < r0 + REC_ROWS && i < nrl; i++) {
        const Rec *r = &REC[rlist[i]];
        int ha = free_ || count_item(r->a) >= r->an, hb = free_ || !r->b || count_item(r->b) >= r->bn;
        int hc = free_ || !r->c || count_item(r->c) >= r->cn, hd = free_ || !r->d || count_item(r->d) >= r->dn;
        int many = r->c != 0;
        int sok = free_ || r->st == 0 || (r->st == 1 ? bench : furn);
        int y = 38 + (i - r0) * 31;
        rect(26, y - 1, 428, 30, i == recCur ? RGBA(255, 255, 255, 65) : RGBA(255, 255, 255, 16));
        int ox = many ? 256 : 166, nx = many ? 316 : 224, ar = many ? 240 : 150;
        rec_part(30, y, r->a, r->an, ha);
        if (r->b) { if (!many) ptext(84, y + 9, 2, 0xFFAAAAAA, "+"); rec_part(many ? 82 : 98, y, r->b, r->bn, hb); }
        if (r->c) rec_part(134, y, r->c, r->cn, hc);
        if (r->d) rec_part(186, y, r->d, r->dn, hd);
        ptext(ar, y + 9, 2, 0xFFAAAAAA, ">");
        rec_part(ox, y, r->out, r->on, 1);
        u32 col = (ha && hb && hc && hd && sok) ? 0xFF55FF55 : ((ha && hb && hc && hd) ? 0xFF3399FF : 0xFF9999AA);
        ptext(nx, y + 4, many ? 1 : 2, col, BI[r->out].n);
        if (r->st && !station) ptext(nx, y + 19, 1, sok ? 0xFFAAAAAA : 0xFF3399FF, r->st == 1 ? "CALISMA MASASI" : "OCAK");
    }
    const Rec *r = &REC[rlist[recCur]];
    if (free_) snprintf(b, sizeof(b), "YARATICI MOD: URETIM BEDAVA");
    else if (r->d) snprintf(b, sizeof(b), "%s %d/%d  %s %d/%d  %s %d/%d  %s %d/%d", BI[r->a].n, count_item(r->a), r->an, BI[r->b].n, count_item(r->b), r->bn, BI[r->c].n, count_item(r->c), r->cn, BI[r->d].n, count_item(r->d), r->dn);
    else if (r->b) snprintf(b, sizeof(b), "SENDE: %s %d/%d   %s %d/%d", BI[r->a].n, count_item(r->a), r->an, BI[r->b].n, count_item(r->b), r->bn);
    else snprintf(b, sizeof(b), "SENDE: %s %d/%d", BI[r->a].n, count_item(r->a), r->an);
    ctext(SCR_W / 2, 232, 1, 0xFFFFFFFF, b);
    snprintf(b, sizeof(b), "TARIF %d / %d", recCur + 1, nrl);
    ctext(SCR_W / 2, 248, 1, 0xFF888888, b);
}
static void draw_craft(void) {
    rect(0, 0, SCR_W, SCR_H, RGBA(0, 0, 0, 180));
    ctext(SCR_W / 2, 6, 2, 0xFF55FFFF, craftSt == 1 ? "CALISMA MASASI" : "OCAK");
    ctext(SCR_W / 2, 24, 1, 0xFFAAAAAA, "YUKARI / ASAGI: TARIF   X: URET   O: KAPAT");
    draw_recipes(craftSt);
    if (msgT > 0) ctext(SCR_W / 2, 259, 1, 0xFF55FFFF, msg);
}
static void draw_chest(void) {
    rect(0, 0, SCR_W, SCR_H, RGBA(0, 0, 0, 185));
    ctext(SCR_W / 2, 5, 2, 0xFF55DDFF, "SANDIK");
    int x0 = (SCR_W - 9 * 30 + 2) / 2;
    const char *nm = NULL;
    for (int i = 0; i < 63 && open_ch >= 0; i++) {
        int row = i / 9, col = i % 9;
        int x = x0 + col * 30, y = row < 3 ? 20 + row * 30 : 122 + (row - 3) * 30 + (row == 6 ? 5 : 0);
        Slot *s = i < 27 ? &chests[open_ch].s[i] : &inv[vis_to_slot(i - 27)];
        slot_draw(x, y, 28, s, 0, 0);
        if (i == chest_cur) { frame_box(x - 2, y - 2, 32, 32, 2, 0xFFFFFFFF); if (s->id) nm = BI[s->id].n; }
    }
    ctext(SCR_W / 2, 112, 1, 0xFFAAAAAA, "ENVANTER");
    if (nm) ptext(6, 24, 1, 0xFF55FFFF, nm);
    ctext(SCR_W / 2, 252, 1, 0xFFFFFFFF, "X: YIGINI AKTAR   KARE: BIR TANE   O: KAPAT");
    if (msgT > 0) ctext(SCR_W / 2, 263, 1, 0xFF55FFFF, msg);
}
static void pal_slot(int x, int y, int s, u8 id) { /* yaratici paleti: kucuk, sayisiz kutu */
    rect(x, y, s, s, RGBA(40, 40, 44, 190));
    rect(x, y, s, 1, RGBA(15, 15, 18, 230)); rect(x, y, 1, s, RGBA(15, 15, 18, 230));
    rect(x, y + s - 1, s, 1, RGBA(170, 170, 180, 200)); rect(x + s - 1, y, 1, s, RGBA(170, 170, 180, 200));
    icon(x + 2, y + 2, s - 4, id);
}
static void draw_inv(void) {
    char b[96];
    rect(0, 0, SCR_W, SCR_H, RGBA(0, 0, 0, 180));
    const char *t0 = mode == 0 ? "BLOKLAR" : "URETIM";
    rect(SCR_W / 2 - 110, 4, 105, 16, invTab == 0 ? RGBA(255,255,255,90) : RGBA(255,255,255,25));
    rect(SCR_W / 2 + 5, 4, 105, 16, invTab == 1 ? RGBA(255,255,255,90) : RGBA(255,255,255,25));
    ctext(SCR_W / 2 - 57, 8, 1, 0xFFFFFFFF, t0);
    ctext(SCR_W / 2 + 57, 8, 1, 0xFFFFFFFF, "ENVANTER");
    if (invTab == 1) {
        ctext(SCR_W / 2, 26, 1, 0xFFAAAAAA, "L / R: SEKME   X: TASI   KARE: BOL   O: KAPAT");
        for (int c = 0; c < 36; c++) {
            int row = c / 9, col = c % 9;
            int x = 96 + col * 32, y = 46 + row * 32 + (row == 3 ? 8 : 0);
            int s = vis_to_slot(c);
            slot_draw(x, y, 30, &inv[s], 0, s == invHeld);
        }
        int row = invCur / 9;
        frame_box(96 + (invCur % 9) * 32 - 2, 46 + row * 32 + (row == 3 ? 8 : 0) - 2, 34, 34, 2, 0xFFFFFFFF);
        int s = vis_to_slot(invCur);
        if (inv[s].id) {
            ctext(SCR_W / 2, 192, 2, 0xFFFFFF55, BI[inv[s].id].n);
            int mxd = max_dur(inv[s].id);
            if (mxd) { snprintf(b, sizeof(b), "DAYANIKLILIK %d/%d", mxd - inv[s].d, mxd); ctext(SCR_W / 2, 208, 1, 0xFFCCCCCC, b); }
        }
    } else if (mode == 0) {
        ctext(SCR_W / 2, 26, 1, 0xFFAAAAAA, "L / R: SEKME   X: HOTBARA AL   KARE / UCGEN: ALT BAR SOLA / SAGA   O: KAPAT");
        int rows = (npal + PAL_COLS - 1) / PAL_COLS, maxsc = rows > PAL_VROWS ? rows - PAL_VROWS : 0, cr = palCur / PAL_COLS;
        if (cr < palScroll) palScroll = cr;                          /* imlec yukari tasti: yukari kay */
        if (cr >= palScroll + PAL_VROWS) palScroll = cr - PAL_VROWS + 1; /* imlec asagi tasti: asagi kay */
        if (palScroll > maxsc) palScroll = maxsc;
        if (palScroll < 0) palScroll = 0;
        int gw = PAL_COLS * PAL_P, x0 = (SCR_W - gw - 8) / 2, y0 = 38;
        for (int r = 0; r < PAL_VROWS; r++)
            for (int c = 0; c < PAL_COLS; c++) {
                int i = (palScroll + r) * PAL_COLS + c;
                if (i >= npal) break;
                pal_slot(x0 + c * PAL_P, y0 + r * PAL_P, PAL_S, pal[i]);
            }
        frame_box(x0 + (palCur % PAL_COLS) * PAL_P - 2, y0 + (cr - palScroll) * PAL_P - 2, PAL_S + 4, PAL_S + 4, 2, 0xFFFFFFFF);
        { /* kaydirma cubugu */
            int tx = x0 + gw + 3, th = PAL_VROWS * PAL_P - 2;
            rect(tx, y0, 4, th, RGBA(255, 255, 255, 35));
            if (maxsc > 0) {
                int bh = th * PAL_VROWS / rows, by;
                if (bh < 10) bh = 10;
                by = y0 + (th - bh) * palScroll / maxsc;
                rect(tx, by, 4, bh, RGBA(255, 255, 255, 190));
            }
        }
        ctext(SCR_W / 2, 200, 2, 0xFFFFFF55, BI[pal[palCur]].n);
        int hx = (SCR_W - 9 * SLOT_HOT) / 2;
        for (int i = 0; i < 9; i++) slot_draw(hx + i * SLOT_HOT, 232, SLOT_HOT, &inv[i], 0, 0);
        frame_box(hx + hot * SLOT_HOT - 2, 230, SLOT_HOT + 4, SLOT_HOT + 4, 2, 0xFFFFFFFF);
    } else {
        ctext(SCR_W / 2, 26, 1, 0xFFAAAAAA, "L / R: SEKME   YUKARI / ASAGI: TARIF   X: URET   O: KAPAT");
        draw_recipes(0);
    }
}

/* ---------------- bolum gorunurlugu ve yukleme ---------------- */
#define UNLOAD_SEC 1.5f      /* bu kadar sure gorulmeyen bolumun mesh'i silinir */
#define PLANT_DIST 46.0f     /* ot, cicek ve ekinlerin cizildigi bolum uzakligi */
#define BUDGET_NEW_US 10000  /* ekranda eksik bolum varken kare basina uretim suresi */
#define BUDGET_UPD_US 4000   /* yalnizca guncelleme gerekirken */
static unsigned short vlist[NSEC];
static int nvis, camsx, camsy, camsz;

static int sec_in_range(int sx, int sy, int sz) {
    float x0 = (float)(sx * CS), z0 = (float)(sz * CS);
    float dx = cam.ex < x0 ? x0 - cam.ex : (cam.ex > x0 + CS ? cam.ex - x0 - CS : 0);
    float dz = cam.ez < z0 ? z0 - cam.ez : (cam.ez > z0 + CS ? cam.ez - z0 - CS : 0);
    if (dx * dx + dz * dz > cam.far * cam.far) return 0;
    return box_in_view(x0, (float)(sy * CS), z0, (float)CS);
}
/* Kameranin bulundugu bolumden baslayip acik bosluklar boyunca yayilir:
 * arkadaki, gorus disindaki ve kapali magaralardaki bolumler listeye girmez. */
static void find_visible(void) {
    static unsigned short q[NSEC * 7 + 8];
    static u8 seen[NSEC]; /* bit 0..5: girilen yuz, bit 6: baslangic */
    int qh = 0, qt = 0;
    memset(seen, 0, sizeof(seen));
    nvis = 0;
    camsx = (int)floorf(cam.ex / CS); camsy = (int)floorf(cam.ey / CS); camsz = (int)floorf(cam.ez / CS);
    int inside = camsx >= 0 && camsx < NCX && camsz >= 0 && camsz < NCZ && camsy >= 0 && camsy < NSY;
    if (inside) {
        int s = SIDX(camsx, camsy, camsz);
        seen[s] = 64; vlist[nvis++] = s; q[qt++] = s * 8 + 6;
    } else {
        int top = camsy >= NSY;
        for (int sy = 0; sy < NSY; sy++) {
            if (top && sy != NSY - 1) continue;
            for (int sz = 0; sz < NCZ; sz++) for (int sx = 0; sx < NCX; sx++) {
                if (!sec_in_range(sx, sy, sz)) continue;
                int s = SIDX(sx, sy, sz), e = top ? 2 : 6;
                seen[s] = 1 << e; vlist[nvis++] = s; q[qt++] = s * 8 + e;
            }
        }
    }
    while (qh < qt) {
        int s = q[qh] / 8, e = q[qh] % 8;
        qh++;
        int sx = s % NCX, sz = (s / NCX) % NCZ, sy = s / (NCX * NCZ);
        if (sec[s].conn_dirty) calc_conn(s);
        for (int d = 0; d < 6; d++) {
            if (d == e) continue;
            /* kameraya dogru geri donulmez */
            if ((d == 0 && sx < camsx) || (d == 1 && sx > camsx) || (d == 2 && sy < camsy) ||
                (d == 3 && sy > camsy) || (d == 4 && sz < camsz) || (d == 5 && sz > camsz)) continue;
            if (!(mtn && !cur_dim) && e < 6 && !(sec[s].conn[e] & (1 << d))) continue; /* dagda gorunurluk elemesi yok */
            int nx = sx + FN[d][0], ny = sy + FN[d][1], nz = sz + FN[d][2];
            if (nx < 0 || ny < 0 || nz < 0 || nx >= NCX || ny >= NSY || nz >= NCZ) continue;
            int n = SIDX(nx, ny, nz), ne = d ^ 1;
            if (seen[n] & (1 << ne)) continue;
            if (!sec_in_range(nx, ny, nz)) continue;
            if (!seen[n]) vlist[nvis++] = n;
            seen[n] |= 1 << ne;
            q[qt++] = n * 8 + ne;
        }
    }
}
/* yalnizca gorunen bolumlerin mesh'ini uretir (yakindan uzaga), uzun suredir gorunmeyenleri siler */
static void stream_sections(void) {
    u64 t0 = sceKernelGetSystemTimeWide();
    int built = 0, urgent = 0, oom = 0, low = 0;
    for (int i = 0; i < nvis; i++) sec[vlist[i]].seen = gt;
    for (int i = 0; i < nvis; i++) {
        Sec *s = &sec[vlist[i]];
        if (!s->dirty) continue;
        int now = full_build || (s->urgent && urgent < 8);
        if (!now && built > 0 && sceKernelGetSystemTimeWide() - t0 > (u64)(s->built ? BUDGET_UPD_US : BUDGET_NEW_US)) continue;
        if (s->urgent) urgent++;
        int ok = build_sec(vlist[i]);
        if (!ok) { /* bellek doldu: once gorunmeyenleri, sonra en uzaktakileri bosalt; yakin bolum bos kalmasin */
            for (int k = 0; k < NSEC; k++) if (sec[k].mem && sec[k].seen != gt) free_sec(&sec[k]);
            ok = build_sec(vlist[i]);
            for (int k = nvis - 1; !ok && k > i; k--)
                if (sec[vlist[k]].mem) { low = 1; free_sec(&sec[vlist[k]]); ok = build_sec(vlist[i]); }
        }
        if (!ok) { oom = low = 1; break; }
        built++;
    }
    full_build = 0;
    if (low && gt - mesh_low_t > 0.3f) { mesh_far = fmaxf(32.0f, fminf(mesh_far, cam.far) - 8.0f); mesh_low_t = gt; }
    else if (!low && mesh_far < 999.0f && gt - mesh_low_t > 8.0f) { mesh_far += 4.0f; mesh_low_t = gt; if (mesh_far > 200.0f) mesh_far = 999.0f; }
    for (int i = 0; i < NSEC; i++) {
        Sec *s = &sec[i];
        if (!s->mem || s->seen == gt) continue; /* bos bolumler bellek tutmaz */
        int sx = i % NCX, sz = (i / NCX) % NCZ, sy = i / (NCX * NCZ);
        int near_ = abs(sx - camsx) <= 1 && abs(sy - camsy) <= 1 && abs(sz - camsz) <= 1;
        if (oom || (!near_ && gt - s->seen > UNLOAD_SEC)) free_sec(s);
    }
}
static void sec_matrix(int si) {
    ScePspFVector3 o = {(float)((si % NCX) * CS), (float)((si / (NCX * NCZ)) * CS), (float)(((si / NCX) % NCZ) * CS)};
    ScePspFVector3 sc = {128.0f, 128.0f, 128.0f}; /* 16 bit kose: 256 birim = 1 blok */
    sceGumLoadIdentity();
    sceGumTranslate(&o);
    sceGumScale(&sc);
}
/* ---- yakin yuz kirpma ----
 * PSP GE, bir kosesi 4096x4096 cizim alaninin disina tasan ucgeni KIRPMAZ, tamamen ATAR.
 * Dar magarada / duvar dibinde yuzler bu yuzden kayboluyordu. Boyle ucgenleri islemcide kirpariz. */
static float cur_zn = 0.3f;   /* o karenin yakin duzlemi */
static int clip_bytes;        /* bu karede display list'ten ayrilan kirpma bellegi */
#define CLIP_BUDGET (384 * 1024) /* list 1 MB: tasmasin */
typedef struct { float x, y, z, u, v, r, g, b, a; } CV;

static float clip_dist(const CV *p, int k, float ox, float oy, float oz) {
    float dx = ox + p->x / 256.0f - cam.ex, dy = oy + p->y / 256.0f - cam.ey, dz = oz + p->z / 256.0f - cam.ez;
    float d = dx * cam.f[0] + dy * cam.f[1] + dz * cam.f[2];
    if (k == 0) return d - cur_zn;
    if (k < 3) { float h = dx * cam.r[0] + dz * cam.r[2]; return d * cam.th * 1.5f + (k == 1 ? h : -h); }
    float w = dx * cam.u[0] + dy * cam.u[1] + dz * cam.u[2];
    return d * cam.tv * 1.5f + (k == 3 ? w : -w);
}
/* 1: GE bu koseyi guvenle isleyemez */
static int clip_needed(const VC *p, float ox, float oy, float oz) {
    float dx = ox + p->x / 256.0f - cam.ex, dy = oy + p->y / 256.0f - cam.ey, dz = oz + p->z / 256.0f - cam.ez;
    float d = dx * cam.f[0] + dy * cam.f[1] + dz * cam.f[2];
    if (d < cur_zn) return 1;
    if (fabsf(dx * cam.r[0] + dz * cam.r[2]) > d * cam.th * 6.0f) return 1;
    return fabsf(dx * cam.u[0] + dy * cam.u[1] + dz * cam.u[2]) > d * cam.tv * 6.0f;
}
static void clip_tri(const VC *v, const unsigned short *ix, int fmt, float ox, float oy, float oz) {
    CV poly[2][10];
    int n = 3, cur = 0, w4 = (fmt == VTW);
    for (int i = 0; i < 3; i++) {
        const VC *s = &v[ix[i]];
        CV *p = &poly[0][i];
        p->x = s->x; p->y = s->y; p->z = s->z; p->u = s->u; p->v = s->v;
        if (w4) { p->r = s->c & 15; p->g = (s->c >> 4) & 15; p->b = (s->c >> 8) & 15; p->a = s->c >> 12; }
        else { p->r = s->c & 31; p->g = (s->c >> 5) & 63; p->b = s->c >> 11; p->a = 0; }
    }
    for (int k = 0; k < 5 && n; k++) {
        const CV *in = poly[cur];
        CV *out = poly[cur ^ 1];
        int m = 0;
        for (int i = 0; i < n; i++) {
            const CV *a = &in[i], *b = &in[(i + 1) % n];
            float da = clip_dist(a, k, ox, oy, oz), db = clip_dist(b, k, ox, oy, oz);
            if (da >= 0) out[m++] = *a;
            if ((da >= 0) != (db >= 0)) {
                float t = da / (da - db);
                const float *fa = &a->x, *fb = &b->x;
                float *fo = &out[m++].x;
                for (int j = 0; j < 9; j++) fo[j] = fa[j] + (fb[j] - fa[j]) * t;
            }
        }
        n = m; cur ^= 1;
    }
    if (n < 3) return;
    int cnt = (n - 2) * 3, bytes = cnt * (int)sizeof(VC);
    if (clip_bytes + bytes > CLIP_BUDGET) return;
    clip_bytes += bytes;
    VC *o = (VC *)sceGuGetMemory(bytes);
    for (int t = 0, q = 0; t < n - 2; t++)
        for (int c = 0; c < 3; c++, q++) {
            const CV *p = &poly[cur][c == 0 ? 0 : t + c];
            int r = (int)(p->r + 0.5f), g = (int)(p->g + 0.5f), b = (int)(p->b + 0.5f), a = (int)(p->a + 0.5f);
            o[q].u = (unsigned short)(p->u + 0.5f);
            o[q].v = (unsigned short)(p->v + 0.5f);
            o[q].c = (unsigned short)(w4 ? (r | (g << 4) | (b << 8) | (a << 12)) : (r | (g << 5) | (b << 11)));
            o[q].x = (short)lrintf(p->x); o[q].y = (short)lrintf(p->y); o[q].z = (short)lrintf(p->z);
        }
    sceGumDrawArray(GU_TRIANGLES, fmt, cnt, 0, o);
}
static void draw_range(const unsigned short *ix, const VC *v, int fmt, int n) {
    while (n > 0) {
        int k = n > 65532 ? 65532 : n;
        sceGumDrawArray(GU_TRIANGLES, fmt | GU_INDEX_16BIT, k, ix, v);
        ix += k; n -= k;
    }
}
/* kameraya yakin bolumler: sorunsuz ucgenler toplu, tasanlar tek tek kirpilarak cizilir */
static void draw_sec_range(int si, const unsigned short *ix, const VC *v, int fmt, int n) {
    float ox = (float)((si % NCX) * CS), oy = (float)((si / (NCX * NCZ)) * CS), oz = (float)(((si / NCX) % NCZ) * CS);
    float dx = fmaxf(0, fmaxf(ox - cam.ex, cam.ex - ox - CS));
    float dy = fmaxf(0, fmaxf(oy - cam.ey, cam.ey - oy - CS));
    float dz = fmaxf(0, fmaxf(oz - cam.ez, cam.ez - oz - CS));
    if (dx * dx + dy * dy + dz * dz > 9.0f) { draw_range(ix, v, fmt, n); return; }
    int run = 0;
    for (int i = 0; i + 2 < n; i += 3) {
        const VC *a = &v[ix[i]];
        if (fabsf(ox + a->x / 256.0f - cam.ex) > 3 || fabsf(oy + a->y / 256.0f - cam.ey) > 3 ||
            fabsf(oz + a->z / 256.0f - cam.ez) > 3) continue;
        if (!clip_needed(a, ox, oy, oz) && !clip_needed(&v[ix[i + 1]], ox, oy, oz) &&
            !clip_needed(&v[ix[i + 2]], ox, oy, oz)) continue;
        draw_range(ix + run, v, fmt, i - run);
        clip_tri(v, ix + i, fmt, ox, oy, oz);
        run = i + 3;
    }
    draw_range(ix + run, v, fmt, n - run);
}
/* normal dunyada (dag bolgesi dahil) uzak bolum duz renk dokuyla cizilir */
static void lod_bind(int si, int *flat) {
    float x = (si % NCX) * CS + 8 - cam.ex, y = (si / (NCX * NCZ)) * CS + 8 - cam.ey, z = ((si / NCX) % NCZ) * CS + 8 - cam.ez;
    float lim = FLAT_DIST + 8.0f;
    int want = !cur_dim && x * x + y * y + z * z > lim * lim;
    if (want == *flat) return;
    *flat = want;
    if (want) { sceGuTexMode(GU_PSM_8888, 0, 0, 0); sceGuTexImage(0, 8, 32, 16, flat_tex); }
    else bind_atlas();
}
static void draw_terrain(void) {
    int flat = 0;
    drawnSecs = 0;
#if MC_BACKFACE_CULL
    sceGuEnable(GU_CULL_FACE);
#endif
    for (int i = 0; i < nvis; i++) { /* yakindan uzaga */
        int si = vlist[i];
        Sec *s = &sec[si];
        if (!s->mem) continue;
        drawnSecs++;
        if (!s->grp[8]) continue;
        float x0 = (float)((si % NCX) * CS), z0 = (float)(((si / NCX) % NCZ) * CS), y0 = (float)((si / (NCX * NCZ)) * CS);
        /* kameraya sirti donuk yuz yonleri GE'ye hic gonderilmez */
        float dx = x0 + 8 - cam.ex, dy = y0 + 8 - cam.ey, dz = z0 + 8 - cam.ez;
        int on[8] = { cam.ex > x0, cam.ex < x0 + CS, cam.ey > y0, cam.ey < y0 + CS, cam.ez > z0, cam.ez < z0 + CS, 1,
                      dx * dx + dy * dy + dz * dz < PLANT_DIST * PLANT_DIST }; /* uzaktaki otlar cizilmez */
        lod_bind(si, &flat);
        sec_matrix(si);
        for (int g = 0; g < 8;) {
            if (!on[g]) { g++; continue; }
            int h = g;
            while (h < 8 && on[h]) h++;
            if (s->grp[h] > s->grp[g]) draw_sec_range(si, s->opi + s->grp[g], s->op, VTC, s->grp[h] - s->grp[g]);
            g = h;
        }
    }
    if (flat) bind_atlas();
    sceGuDisable(GU_CULL_FACE);
    sceGumLoadIdentity();
}
static void draw_water(void) {
    int flat = 0;
    for (int i = nvis - 1; i >= 0; i--) { /* uzaktan yakina */
        Sec *s = &sec[vlist[i]];
        if (!s->mem || !s->ntr) continue;
        lod_bind(vlist[i], &flat);
        sec_matrix(vlist[i]);
        draw_sec_range(vlist[i], s->tri, s->tr, VTW, s->ntr);
    }
    if (flat) bind_atlas();
    sceGumLoadIdentity();
}

/* kameranin en yakin kati bloga uzakligi (0 = blogun icinde) */
static float eye_clearance(float ex, float ey, float ez) {
    float best = 4.0f;
    int cx = (int)floorf(ex), cy = (int)floorf(ey), cz = (int)floorf(ez);
    for (int y = cy - 1; y <= cy + 1; y++)
        for (int z = cz - 1; z <= cz + 1; z++)
            for (int x = cx - 1; x <= cx + 1; x++) {
                u8 b = gb(x, y, z);
                if (!solid_b(b)) continue;
                float qq[2][6]; int nbx = 1; block_box(b, qq[0]);
                if (block_box2(b, qq[1])) nbx = 2;
                for (int bi = 0; bi < nbx; bi++) {
                    const float *q = qq[bi];
                    float dx = fmaxf(0, fmaxf(x + q[0] - ex, ex - x - q[3]));
                    float dy = fmaxf(0, fmaxf(y + q[1] - ey, ey - y - q[4]));
                    float dz = fmaxf(0, fmaxf(z + q[2] - ez, ez - z - q[5]));
                    float d = sqrtf(dx * dx + dy * dy + dz * dz);
                    if (d < best) best = d;
                }
            }
    return best;
}

/* ---------------- ana dongu ---------------- */
/* ================= KURUCU BABA: canlanan heykel boss'u (aydinlik dunya) =================
 * Heykel BLOK DEGIL, kodla uretilen bir modeldir: tas kaide + siyah bust (omuz, boyun, kafa) + yuzde yalnizca cizgiler
 * (kas cizgisi, burun, cene hatti) + uzun duz beyaz sac (tek parca yuksek levha ve omuza dokulen teller).
 * SAC UZATMA KITABI heykelin onundeki altin kaideye (GOLDB) konunca baslar:
 *  - heykelin etrafinda daire bir ADA ARENASI olusur (hendekle cevrili); sac canlanir ve uzar, kas cizgileri parlar.
 *  - saldirilar: SAC SUTUNU (ortadan oyuncunun bulundugu yere firlatilir, 1-3 adet) ve SAC KAMCISI (yerde donen kamci, ustunden zipla).
 *  - olunce: sac kirilip yere duser, heykel parcalara ayrilip parca parca yerin altina batar.
 * Durum bellekte tutulur; kayit yuklenince heykel (kitap harcanmis olsa bile) yeniden saglam gorunur. */
#define FB_HP 220.0f
#define FB_R 14.5f
static float fb_hx(void) { return fbs.cx + 0.5f; }
static float fb_hz(void) { return fbs.cz + 0.5f; }
static float fb_gy(void) { return fbs.g + 1.0f; } /* zemin ust yuzeyi */
/* ---- model: bir kez uretilir (model uzayi: orijin kaidenin zemin merkezi, on yuz -z) ---- */
typedef struct { float p[4][3], n[3], c[3]; u8 col[3], kind; float dly, dx, dz; } FFace;
enum { FK_BODY, FK_LINE, FK_HAIR, FK_BASE, FK_FRINGE };
#define FM_MAX 2400
static FFace fm[FM_MAX];
static int fm_n, fm_built;
static void fm_quad(const float *a, const float *b, const float *c, const float *d, int r, int g, int bl, int kind, const float *out) {
    if (fm_n >= FM_MAX) return;
    FFace *f = &fm[fm_n++];
    memcpy(f->p[0], a, 12); memcpy(f->p[1], b, 12); memcpy(f->p[2], c, 12); memcpy(f->p[3], d, 12);
    float u[3] = {c[0] - a[0], c[1] - a[1], c[2] - a[2]}, v[3] = {d[0] - b[0], d[1] - b[1], d[2] - b[2]};
    float n[3] = {u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]};
    float l = sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]) + 1e-6f;
    for (int i = 0; i < 3; i++) { n[i] /= l; f->c[i] = (a[i] + b[i] + c[i] + d[i]) * 0.25f; }
    if (out && n[0] * out[0] + n[1] * out[1] + n[2] * out[2] < 0) for (int i = 0; i < 3; i++) n[i] = -n[i]; /* disa donuk normal */
    memcpy(f->n, n, 12);
    f->col[0] = (u8)r; f->col[1] = (u8)g; f->col[2] = (u8)bl; f->kind = (u8)kind;
    u32 h = (u32)fm_n * 2654435761u; /* parcalanirken her yuzun kendi gecikmesi / savrulmasi */
    f->dly = ((h >> 8) & 255) / 255.0f * 1.7f; f->dx = (((h >> 16) & 255) / 255.0f - 0.5f) * 1.6f; f->dz = (((h >> 4) & 255) / 255.0f - 0.5f) * 1.6f;
}
static void fm_box(float cx, float cy, float cz, float hx, float hy, float hz, int r, int g, int b, int kind) {
    float P[8][3];
    for (int i = 0; i < 8; i++) { P[i][0] = cx + ((i & 1) ? hx : -hx); P[i][1] = cy + ((i & 2) ? hy : -hy); P[i][2] = cz + ((i & 4) ? hz : -hz); }
    static const int F[6][4] = {{1, 3, 7, 5}, {4, 6, 2, 0}, {2, 3, 7, 6}, {0, 1, 5, 4}, {4, 5, 7, 6}, {0, 1, 3, 2}};
    static const float O[6][3] = {{1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}};
    for (int f = 0; f < 6; f++) fm_quad(P[F[f][0]], P[F[f][1]], P[F[f][2]], P[F[f][3]], r, g, b, kind, O[f]);
}
/* ---- blok model: kullanicinin cizimine gore (siyah yuz, kapali gozler, uzun burun, yuksek beyaz sac) ----
 * Her harf 0.5 blokluk bir kup: H ust sac, F kakul / yan tutam, K siyah ten, L yuz cizgisi, N burun */
#define FV_W 17
#define FV_H 32
#define FV_D 11
#define FV_S 0.5f
#define FV_Y 2.1f   /* kaide ustu */
static const char *const FV_MAP[FV_H] = {
    "..HHHHHHHHHHHHH..",
    "..HHHHHHHHHHHHHH.",
    "..HHHHHHHHHHHHHH.",
    "..HHHHHHHHHHHHHH.",
    "..HHHHHHHHHHHHH..",
    "..HHHHHHHHHHHHH..",
    "..HHHHHHHHHHHHH..",
    "..HHHHHHHHHHHHH..",
    "..HHHHHHHHHHHHH..",
    "..HHHHHHHHHHHHH..",
    ".FFKKFFFFFFFFFFF.",
    ".FKKKKFFFFFFFFFF.",
    ".FKKKKKFFFFKKFFF.",
    ".FKKKKKKFFKKKKFF.",
    ".FKKKKKKFFKKKKKF.",
    ".FKKKKKKKFKKKKKF.",
    ".FKKKKKKKNKKKKKF.",
    ".FKKKKKKKNKKKKKF.",
    "FFKKKKKKKNKKKKKFF",
    "FFKKKKKKKNKKKKKFF",
    "FFKKKKKKKNKKKKKF.",
    ".FKKKKKKKNKKKKKF.",
    ".FKKKKKKNNNKKKKF.",
    ".FKKKKKKKKKKKKFF.",
    ".FFKKKKKKKKKKKFF.",
    "..FKKKKKKKKKKKF..",
    "..FKKKKKKKKKKKF..",
    "....KKKKKKKKK....",
    "....KKKKKKKKK....",
    "...KKKKKKKKKKK...",
    "..KKKKKKKKKKKKK..",
    "KKKKKKKKKKKKKKKKK"
};
static u8 fv[FV_D][FV_H][FV_W]; /* 0 bos, 1 ten, 2 cizgi, 3 kakul, 4 ust sac; z: 0 = on */
static u8 fv_at(int x, int y, int z) { return (x < 0 || y < 0 || z < 0 || x >= FV_W || y >= FV_H || z >= FV_D) ? 0 : fv[z][y][x]; }
static void fv_fill(int x, int y, int z0, int z1, u8 v) { for (int z = z0; z <= z1; z++) fv[z][y][x] = v; }
static void fv_make(void) {
    memset(fv, 0, sizeof(fv));
    for (int y = 0; y < FV_H; y++) {
        const char *row = FV_MAP[FV_H - 1 - y]; /* y: alttan yukari */
        int top = FV_H - 1 - y;
        for (int x = 0; x < FV_W; x++) {
            char c = row[x];
            if (c == '.') continue;
            int edge = x == 0 || x == FV_W - 1 || row[x - 1] == '.' || row[x + 1] == '.';
            int front = top >= 27 ? (top >= 29 ? 3 : 4) : (edge || top >= 25 ? 3 : 2); /* yuvarlatilmis kafa */
            int back = edge ? 8 : 9;
            if (c == 'H') { fv_fill(x, y, front, back, 4); continue; }
            if (c == 'F') { /* sac: yuzun onune tasar, arkada perde */
                int side = x <= 2 || x >= FV_W - 3;
                if (!side) fv_fill(x, y, 3, 8, 1);
                fv_fill(x, y, side ? 2 : 1, side ? 4 : 2, 3);
                fv_fill(x, y, 9, 9, 3);
                continue;
            }
            fv_fill(x, y, front, back, 1);
            if (c == 'L') fv[front][y][x] = 2;
            if (c == 'N') fv[front - 1][y][x] = 2; /* burun disari cikar */
            if (top >= 10 && top < 27) fv_fill(x, y, 9, 9, 3);
        }
    }
}
static void fm_build(void) {
    static const int D[6][3] = {{1,0,0},{-1,0,0},{0,1,0},{0,-1,0},{0,0,1},{0,0,-1}};
    static const u8 COL[5][3] = {{0,0,0}, {30,30,34}, {92,92,102}, {232,232,236}, {236,236,238}};
    static const int KIND[5] = {0, FK_BODY, FK_LINE, FK_FRINGE, FK_HAIR};
    const int N[3] = {FV_W, FV_H, FV_D};
    fm_n = 0; fm_built = 1;
    fm_box(0, 0.45f, 0, 3.3f, 0.45f, 3.3f, 150, 150, 142, FK_BASE);
    fm_box(0, 1.5f, 0, 2.5f, 0.6f, 2.5f, 134, 134, 128, FK_BASE);
    fv_make();
    for (int f = 0; f < 6; f++) { /* yalnizca gorunen yuzler; 2x2 ayni blok tek yuz olur */
        int a = f / 2, u = (a + 1) % 3, w = (a + 2) % 3;
        float out[3] = {(float)D[f][0], (float)D[f][1], (float)D[f][2]};
        for (int s = 0; s < N[a]; s++)
            for (int j = 0; j < N[w]; j += 2)
                for (int i = 0; i < N[u]; i += 2) {
                    u8 t[4]; int p[4][3];
                    for (int k = 0; k < 4; k++) {
                        p[k][a] = s; p[k][u] = i + (k & 1); p[k][w] = j + (k >> 1);
                        t[k] = fv_at(p[k][0], p[k][1], p[k][2]);
                        if (t[k] && fv_at(p[k][0] + D[f][0], p[k][1] + D[f][1], p[k][2] + D[f][2])) t[k] = 0;
                    }
                    int merged = t[0] && t[0] == t[1] && t[0] == t[2] && t[0] == t[3];
                    for (int k = 0; k < (merged ? 1 : 4); k++) {
                        if (!t[k]) continue;
                        float q[4][3], sz = merged ? 2.0f : 1.0f;
                        for (int c = 0; c < 4; c++) {
                            float g[3] = {(float)p[k][0], (float)p[k][1], (float)p[k][2]};
                            g[a] += D[f][a] > 0 ? 1 : 0;
                            g[u] += (c == 1 || c == 2) ? sz : 0;
                            g[w] += (c >= 2) ? sz : 0;
                            q[c][0] = (g[0] - FV_W * 0.5f) * FV_S;
                            q[c][1] = FV_Y + g[1] * FV_S;
                            q[c][2] = (g[2] - FV_D * 0.5f) * FV_S;
                        }
                        int v = t[k], j8 = (int)((((u32)(i * 7 + j * 13 + s * 5 + k)) * 2654435761u) >> 29); /* blok tonu */
                        int d = v >= 3 ? -j8 * 2 : j8;
                        fm_quad(q[0], q[1], q[2], q[3], COL[v][0] + d, COL[v][1] + d, COL[v][2] + d, KIND[v], out);
                    }
                }
    }
}
/* modeli cizer. hair: levha/teller gorunsun; lc: cizgi rengi; sink >= 0: parcalanma suresi */
static int fm_white;
static void fm_draw(float ox, float oy, float oz, int hair, float sink) {
    const float L[3] = {0.35f, 0.75f, -0.55f};
    for (int i = 0; i < fm_n; i++) {
        const FFace *f = &fm[i];
        if (f->kind == FK_HAIR && !hair) continue;
        float dx = 0, dy = 0, dz = 0;
        if (sink >= 0) {
            float tt = sink - f->dly;
            if (tt > 0) { dy = -3.2f * tt * tt - 0.4f * tt; dx = f->dx * tt; dz = f->dz * tt; if (f->c[1] + dy < -0.6f) continue; /* yerin altina indi */ }
        }
        float vx = cam.ex - (ox + f->c[0] + dx), vy = cam.ey - (oy + f->c[1] + dy), vz = cam.ez - (oz + f->c[2] + dz);
        if (f->n[0] * vx + f->n[1] * vy + f->n[2] * vz <= 0) continue; /* arka yuz */
        float dot = f->n[0] * L[0] + f->n[1] * L[1] + f->n[2] * L[2];
        float sh = (f->kind == FK_HAIR || f->kind == FK_FRINGE) ? 0.8f + 0.25f * dot : (f->kind == FK_BASE ? 0.75f + 0.3f * dot : 0.6f + 0.95f * fmaxf(0, dot));
        u8 col[3] = {f->col[0], f->col[1], f->col[2]};
        if (f->kind == FK_LINE) sh = 1.0f; /* burun: sabit gri, sinirlenince renk degismez */
        if (fm_white) { /* gokten inen beyaz heykel */
            int w = f->kind == FK_LINE ? 175 : (f->kind == FK_BASE ? 205 : (f->kind == FK_BODY ? 226 : 250));
            col[0] = col[1] = (u8)w; col[2] = (u8)(w > 250 ? 255 : w + 5); sh = 0.8f + 0.2f * fmaxf(0, dot);
        }
        u32 cc = mk(col, sh, 255);
        V3 *v = vbuf(6);
        static const int T[6] = {0, 1, 2, 0, 2, 3}; /* GU_CULL_FACE kapali: tek sargi yeter */
        for (int k = 0; k < 6; k++) {
            int q = T[k];
            v[k].u = v[k].v = 0; v[k].c = cc;
            v[k].x = ox + f->p[q][0] + dx; v[k].y = oy + f->p[q][1] + dy; v[k].z = oz + f->p[q][2] + dz;
        }
        vdraw(v, 6);
    }
}
/* bir sutunu hedef yukseklige getirir: ustu temizlenir (water: SEA'ya kadar su), altina dolgu */
static void fb_col(int x, int z, int top, u8 tb, int water) {
    int ymax = fbs.g + 22;
    if (ymax > WY - 2) ymax = WY - 2;
    for (int y = top + 1; y <= ymax; y++) sb(x, y, z, (water && y <= SEA) ? WATER : AIR);
    sb(x, top, z, tb);
    for (int y = top - 1; y >= top - 3 && y > 1; y--) sb(x, y, z, tb == SAND ? SAND : DIRT);
    for (int y = top - 4; y > 1; y--) { u8 b = gb(x, y, z); if (b != AIR && !is_water(b)) break; sb(x, y, z, STONE); }
}
/* ada arenasi: ic daire cimli zemin, kumlu halka, hendek (su), dis kumsal. Tas meydan oldugu gibi kalir. */
static void fb_build_arena(void) {
    int cx = fbs.cx, cz = fbs.cz, g = fbs.g;
    sb_bg = 1;
    for (int z = cz - 21; z <= cz + 21; z++)
        for (int x = cx - 21; x <= cx + 21; x++) {
            if (x < 4 || z < 4 || x >= WX - 4 || z >= WZ - 4) continue;
            if (x >= cx - 4 && x <= cx + 4 && z >= cz - 7 && z <= cz + 3) continue;
            float dx = (float)(x - cx), dz = (float)(z - cz), r = sqrtf(dx * dx + dz * dz);
            if (r <= FB_R) fb_col(x, z, g, r > 12.5f ? SAND : GRASS, 0);
            else if (r <= 15.6f) fb_col(x, z, SEA + 1, SAND, 0);          /* ic basamak: hendekten arenaya cikis */
            else if (r <= 18.6f) fb_col(x, z, SEA - 3, SAND, 1);          /* hendek */
            else if (r <= 19.8f && topy[x + WX * z] <= SEA + 3) fb_col(x, z, SEA + 1, SAND, 0); /* dis kumsal */
        }
    sb_bg = 0;
}
static void fb_begin(void) {
    memset(fbs.pil, 0, sizeof(fbs.pil)); memset(fbs.deb, 0, sizeof(fbs.deb));
    fb_build_arena();
    fbs.state = FS_WAKE; fbs.t = 0; fbs.hp = FB_HP; fbs.hair = 3.0f; fbs.phase2 = 0; fbs.atk = 0; fbs.cool = 1.0f; fbs.last = 0;
    fbs.shk = 1.0f;
    snd(SN_RUMBLE, 1.0f, 0.7f);
    say("HEYKEL UYANIYOR...");
}
static void fb_hurt_player(float d, float fx, float fz) {
    hurt(d);
    pl.vx += fx; pl.vz += fz; if (pl.vy < 5.0f) pl.vy = 5.0f;
}
/* kaide kare (yari kenar 3.3) icine girilemez; heykel blok olmadigi icin carpisma burada */
static void founder_push(void) {
    float hx = fb_hx(), hz = fb_hz(), gy = fb_gy(), lim = 3.3f + 0.35f;
    if (pl.y >= gy + 2.1f || pl.y + 1.8f <= gy) return;
    float dx = pl.x - hx, dz = pl.z - hz;
    if (fabsf(dx) >= lim || fabsf(dz) >= lim) return;
    if (lim - fabsf(dx) < lim - fabsf(dz)) { pl.x = hx + (dx >= 0 ? lim : -lim); pl.vx = 0; }
    else { pl.z = hz + (dz >= 0 ? lim : -lim); pl.vz = 0; }
}
/* nisan: kaide, govde ya da sac. Uyanma / olum sirasinda da isabet sayilir ama hasar verilmez. */
static int founder_target(int hit, int x, int y, int z, float dist, float *out) {
    if (cur_dim != 1 || !reborn || !fb_have || fbs.state == FS_IDLE || fbs.state == FS_DONE) return 0;
    float dx, dy, dz; look_dir(&dx, &dy, &dz);
    float ex = pl.x, ey = pl.y + eyeH, ez = pl.z, gy = fb_gy();
    for (float t = 0.3f; t < 5.5f; t += 0.15f) {
        float px = ex + dx * t, py = ey + dy * t, pz = ez + dz * t;
        float bx = px - fb_hx(), bz = pz - fb_hz(), d2 = bx * bx + bz * bz;
        int in = (d2 < 3.5f * 3.5f && py > gy && py < gy + 2.1f) || (d2 < 3.6f * 3.6f && py >= gy + 2.1f && py < gy + 19.0f);
        if (in) { if (hit && dist < t) return 0; *out = t; return 1; }
    }
    return 0;
}
static void founder_hit(float dmg) {
    if (fbs.state != FS_FIGHT) return;
    fbs.hp -= dmg; fbs.hurt = 0.18f;
    snd_at(SN_HIT, fb_hx(), fb_gy() + 6.0f, fb_hz(), 1.0f, 0.6f);
    if (fbs.hp <= 0) {
        fbs.hp = 0; fbs.state = FS_DYING; fbs.t = 0; fbs.atk = 0; fbs.shk = 1.0f;
        memset(fbs.pil, 0, sizeof(fbs.pil));
        for (int i = 0; i < 26; i++) { /* sac kirilir: parcalar firlayip yere duser */
            FDeb *d = &fbs.deb[i];
            float a = rndf() * 2 * PI, sp = 2.0f + rndf() * 5.0f, hy = fb_gy() + 14.0f;
            int big = i < 6;
            d->on = 1; d->x = fb_hx() + cosf(a) * rndf() * 1.5f; d->z = fb_hz() + sinf(a) * rndf() * 1.5f; d->y = hy + rndf() * 4.0f;
            d->vx = cosf(a) * sp; d->vz = sinf(a) * sp; d->vy = 2.0f + rndf() * 6.0f;
            d->hx = d->hz = big ? 0.45f + rndf() * 0.3f : 0.14f + rndf() * 0.1f;
            d->hy = big ? 0.5f + rndf() * 0.4f : 0.4f + rndf() * 0.7f;
            d->life = 600;
        }
        snd(SN_ROAR, 1.0f, 0.55f); snd(SN_RUMBLE, 1.0f, 0.7f);
        say("KURUCU BABA'NIN SACI KIRILDI!");
        return;
    }
    if (!fbs.phase2 && fbs.hp <= FB_HP * 0.5f) {
        fbs.phase2 = 1; fbs.atk = 0; fbs.cool = 1.2f; fbs.shk = 1.0f;
        memset(fbs.pil, 0, sizeof(fbs.pil));
        snd(SN_ROAR, 1.0f, 1.1f);
        say("KURUCU BABA OFKELENDI!");
    }
}
static void fb_pick(float d) {
    int a = d < 8.0f ? (rndf() < 0.65f ? 2 : 1) : (rndf() < 0.8f ? 1 : 2);
    if (a == fbs.last && rndf() < 0.55f) a = (a == 1) ? 2 : 1;
    fbs.last = a; fbs.atk = a; fbs.at = 0; fbs.hitFlag = 0;
    if (a == 1) { /* sac sutunu: hedefler simdiden isaretlenir, oyuncu kacabilir */
        fbs.nvol = fbs.phase2 ? 3 : 1;
        for (int i = 0; i < fbs.nvol; i++) {
            FPil *p = &fbs.pil[i];
            float tx = pl.x + (i ? (rndf() - 0.5f) * 9.0f : 0), tz = pl.z + (i ? (rndf() - 0.5f) * 9.0f : 0);
            float ox = tx - fb_hx(), oz = tz - fb_hz(), od = sqrtf(ox * ox + oz * oz);
            if (od > FB_R - 1.0f) { tx = fb_hx() + ox / od * (FB_R - 1.0f); tz = fb_hz() + oz / od * (FB_R - 1.0f); }
            memset(p, 0, sizeof(*p)); p->on = 1; p->stage = 0; p->tx = tx; p->tz = tz;
        }
    } else { /* sac kamcisi: yerde bir tur doner */
        fbs.wdir = (rnd() & 1) ? 1.0f : -1.0f;
        fbs.sweeps = fbs.phase2 ? 2 : 1;
        fbs.wa = atan2f(pl.z - fb_hz(), pl.x - fb_hx()) - fbs.wdir * 1.2f;
        fbs.wa0 = fbs.wa;
    }
    snd_at(SN_CHARGE, fb_hx(), fb_gy() + 9.0f, fb_hz(), 1.0f, a == 1 ? 0.9f : 0.6f);
}
static void fb_reward(void);
static void fb_extra_update(float dt);
static void dz_update(float dt);
static void dz_draw(void);
static void vl_update(float dt);
static void req_build(void);
static void map_hud(void);
static void founder_update(float dt) {
    if (fbs.hurt > 0) fbs.hurt -= dt;
    fbs.shk = fmaxf(0, fbs.shk - dt * 1.3f);
    if (cur_dim != 1 || !reborn) { /* baska boyutta: savas durur, can dolar */
        fbs.shake = 0; fbs.req = 0;
        if (fbs.state == FS_FIGHT) { fbs.hp = FB_HP; fbs.atk = 0; memset(fbs.pil, 0, sizeof(fbs.pil)); }
        return;
    }
    fb_extra_update(dt);
    if (!fb_have) { if (!ws_on) fbs.shake = 0; fbs.req = 0; return; }
    founder_push();
    if (fbs.req) { fbs.req = 0; if (fbs.state == FS_IDLE) fb_begin(); }
    if (fbs.state == FS_IDLE || fbs.state == FS_DONE) { if (!ws_on) fbs.shake = 0; return; }
    float hx = fb_hx(), hz = fb_hz(), gy = fb_gy();
    float pdx = pl.x - hx, pdz = pl.z - hz, pd = sqrtf(pdx * pdx + pdz * pdz) + 0.001f;
    fbs.shake = fbs.shk * clampf(1.0f - pd / 34.0f, 0, 1);
    switch (fbs.state) {
    case FS_WAKE:
        fbs.t += dt;
        fbs.hair = 3.0f + 6.0f * clampf(fbs.t / 4.0f, 0, 1);
        fbs.shk = fmaxf(fbs.shk, 0.25f + 0.3f * (fbs.t / 4.0f));
        if ((int)(fbs.t / 0.3f) != (int)((fbs.t - dt) / 0.3f))
            spawn_particles(fbs.cx - 3 + (int)(rnd() % 7), fbs.g + 1, fbs.cz - 3 + (int)(rnd() % 7), (rnd() & 1) ? STONE : DARKROCK);
        if (fbs.t >= 4.0f) {
            fbs.state = FS_FIGHT; fbs.t = 0; fbs.cool = 1.0f;
            snd(SN_ROAR, 1.0f, 0.75f); fbs.shk = 1.0f;
            say("KURUCU BABA UYANDI!");
        }
        break;
    case FS_FIGHT: {
        if (fbs.cool > 0) fbs.cool -= dt;
        if (fbs.atk == 0) {
            if (fbs.cool <= 0 && pd < 28.0f) fb_pick(pd);
        } else if (fbs.atk == 1) { /* SAC SUTUNU */
            fbs.at += dt;
            for (int i = 0; i < fbs.nvol; i++) {
                FPil *p = &fbs.pil[i];
                if (!p->on) continue;
                if (p->stage == 0 && fbs.at >= 1.0f + i * 0.2f) { /* firlat */
                    p->stage = 1; p->t = 0; p->sx = hx; p->sy = gy + 17.0f; p->sz = hz;
                    snd_at(SN_FUSE, hx, gy + 10.0f, hz, 0.9f, 0.5f);
                } else if (p->stage == 1) {
                    p->t += dt;
                    float u = clampf(p->t / 0.85f, 0, 1);
                    p->x = lerp(p->sx, p->tx, u); p->z = lerp(p->sz, p->tz, u);
                    p->y = lerp(p->sy, gy + 2.0f, u) + sinf(u * PI) * 3.0f;
                    if (u >= 1.0f) { /* indi: carpma */
                        p->stage = 2; p->t = 0; p->hit = 0;
                        snd_at(SN_BOOM, p->tx, gy, p->tz, 1.0f, 0.8f); fbs.shk = fmaxf(fbs.shk, 0.5f);
                        for (int k = 0; k < 3; k++) spawn_particles((int)p->tx + (int)(rnd() % 3) - 1, fbs.g, (int)p->tz + (int)(rnd() % 3) - 1, STONE);
                        float ex = pl.x - p->tx, ez = pl.z - p->tz, ed = sqrtf(ex * ex + ez * ez) + 0.001f;
                        if (ed < 1.9f && pl.y < gy + 5.0f) { fb_hurt_player(4.0f, ex / ed * 6.0f, ez / ed * 6.0f); p->hit = 1; }
                    }
                } else if (p->stage == 2) {
                    p->t += dt;
                    float ex = pl.x - p->tx, ez = pl.z - p->tz, ed = sqrtf(ex * ex + ez * ez) + 0.001f;
                    if (ed < 1.0f && pl.y < gy + 5.0f) fb_hurt_player(2.0f, ex / ed * 5.0f, ez / ed * 5.0f);
                    if (p->t >= 1.4f) p->on = 0;
                }
            }
            if (fbs.at >= 3.4f) { fbs.atk = 0; fbs.cool = fbs.phase2 ? 0.7f : 1.5f; memset(fbs.pil, 0, sizeof(fbs.pil)); }
        } else { /* SAC KAMCISI */
            fbs.at += dt;
            float sd = fbs.phase2 ? 2.0f : 2.6f, tot = sd * fbs.sweeps;
            if (fbs.at > 0.9f) {
                float u = clampf((fbs.at - 0.9f) / tot, 0, 1);
                fbs.wa = fbs.wa0 + fbs.wdir * u * 2.0f * PI * fbs.sweeps;
                float c = cosf(fbs.wa), s = sinf(fbs.wa);
                float along = pdx * c + pdz * s, perp = fabsf(-pdx * s + pdz * c);
                if (along > 3.2f && along < 10.8f && perp < 1.0f && pl.y < gy + 0.8f) fb_hurt_player(3.5f, -pdx / pd * 6.0f, -pdz / pd * 6.0f);
                if ((int)((fbs.at - 0.9f) / 0.35f) != (int)((fbs.at - 0.9f - dt) / 0.35f)) snd_at(SN_CHARGE, hx, gy + 1.0f, hz, 0.6f, 1.3f);
                if (u >= 1.0f) { fbs.atk = 0; fbs.cool = fbs.phase2 ? 0.7f : 1.5f; }
            }
        }
        break; }
    case FS_DYING:
        fbs.t += dt;
        fbs.shk = fmaxf(fbs.shk, 0.35f);
        if ((int)(fbs.t / 0.25f) != (int)((fbs.t - dt) / 0.25f))
            spawn_particles(fbs.cx - 1 + (int)(rnd() % 3), fbs.g + 9 + (int)(rnd() % 7), fbs.cz - 1 + (int)(rnd() % 3), (rnd() & 1) ? STONE : DARKROCK);
        if (fbs.t >= 3.2f) { fbs.state = FS_SINK; fbs.t = 0; snd(SN_RUMBLE, 1.0f, 0.55f); say("HEYKEL PARCALANIYOR..."); }
        break;
    case FS_SINK:
        fbs.t += dt;
        fbs.shk = fmaxf(fbs.shk, 0.3f);
        if ((int)(fbs.t / 0.2f) != (int)((fbs.t - dt) / 0.2f)) {
            spawn_particles(fbs.cx - 3 + (int)(rnd() % 7), fbs.g + 1, fbs.cz - 3 + (int)(rnd() % 7), (rnd() & 1) ? STONE : DARKROCK);
            snd_at(SN_STONE, hx, gy + 2.0f, hz, 0.8f, 0.6f + rndf() * 0.3f);
        }
        if (fbs.t >= 4.2f) { /* hepsi yerin altina indi: kitap kaidesi de gider */
            sb_bg = 1; sb(fb_x, fb_y, fb_z, AIR); sb_bg = 0;
            fbs.state = FS_DONE; fb_have = 0; fb_on = 0;
            fb_reward();
        }
        break;
    default: break;
    }
}
/* heykel (kod modeli) + canli sac, kamci, sutunlar, kirik parcalar */
static void draw_founder_boss(void) {
    if (cur_dim != 1 || !reborn || !fb_have || fbs.state == FS_DONE) return;
    float hx = fb_hx(), hz = fb_hz(), gy = fb_gy();
    if (!in_view(hx, gy + 9.0f, hz, 15.0f)) return;
    if (!fm_built) fm_build();
    baton = 1;
    int alive = fbs.state == FS_WAKE || fbs.state == FS_FIGHT;
    float sx = 0, sz = 0;
    if (fbs.shk > 0.05f) { sx = sinf(gt * 70) * 0.04f * fbs.shk; sz = sinf(gt * 63 + 1) * 0.04f * fbs.shk; }
    fm_draw(hx + sx, gy, hz + sz, fbs.state == FS_IDLE, fbs.state == FS_SINK ? fbs.t : -1.0f);
    int hr = fbs.hurt > 0 ? 70 : 0;
    if (alive) { /* canli sac: levha + uzayan teller */
        float base = gy + 13.1f;
        float grow = clampf((fbs.hair - 3.0f) / 6.0f, 0, 1);
        float mh = lerp(2.5f, 1.7f, grow), mwx = lerp(3.4f, 2.6f, grow), mwz = lerp(1.6f, 1.3f, grow);
        float gather = (fbs.state == FS_FIGHT && fbs.atk == 1 && fbs.at < 1.0f) ? 0.4f : 1.0f; /* sutun atmadan once sac toplanir */
        box(hx, base + mh, hz + 0.2f, mwx, mh, mwz, 0, 232, 232 - hr / 2, 238 - hr / 2);
        const int NS = 7, K = 12;
        for (int s = 0; s < NS; s++) {
            float a = s * (2.0f * PI / NS) + 0.4f;
            float px = hx + cosf(a) * mwx * 0.7f, py = base + mh * 1.6f, pz = hz + 0.2f + sinf(a) * mwz * 0.7f;
            float seg = fbs.hair / K;
            for (int k = 1; k <= K; k++) {
                float tilt = (0.3f + k * 0.14f) * gather + sinf(gt * 1.8f + s * 1.3f + k * 0.45f) * 0.1f * (k * 0.1f);
                px += cosf(a) * sinf(tilt) * seg; py += cosf(tilt) * seg; pz += sinf(a) * sinf(tilt) * seg;
                if (py < gy + 0.35f) py = gy + 0.35f;
                float sz2 = 0.55f - k * 0.02f;
                int c = (k & 1) ? 238 : 218;
                box(px, py, pz, sz2, sz2, sz2, 0, c, c - hr / 2, c + 4 - hr / 2);
            }
        }
    }
    /* saldiri efektleri: orgulu sac, donen hedef halkasi, sok dalgasi, kamci */
    for (int i = 0; i < 4; i++) {
        FPil *p = &fbs.pil[i];
        if (!p->on) continue;
        if (p->stage == 1) { /* ucan sac burgusu: arkasinda incelen kuyruk */
            for (int j = 0; j < 9; j++) {
                float u = clampf(p->t / 0.85f - j * 0.035f, 0, 1), sz = 0.42f - j * 0.035f;
                float x = lerp(p->sx, p->tx, u), z = lerp(p->sz, p->tz, u), y = lerp(p->sy, gy + 2.0f, u) + sinf(u * PI) * 3.0f;
                for (int k = 0; k < 3; k++) {
                    float a = gt * 14 - j * 0.6f + k * 2.094f, rr = 0.55f - j * 0.04f;
                    box(x + cosf(a) * rr, y + sinf(a * 0.7f) * 0.2f, z + sinf(a) * rr, sz, sz, sz, a, 246 - j * 6, 246 - j * 6, 252 - j * 4);
                }
            }
        } else if (p->stage == 2) { /* yerden fiskiran burgulu sutun */
            float rise = clampf(p->t / 0.15f, 0, 1), fall = p->t > 1.1f ? clampf(1.0f - (p->t - 1.1f) / 0.3f, 0, 1) : 1.0f, h = 5.6f * rise * fall;
            for (int k = 0; k < 5; k++)
                for (int j = 0; j < 7; j++) {
                    float v = j / 6.0f, a = k * 1.2566f + v * 3.4f + gt * 3, rr = 0.75f * (1.0f - v * 0.7f), sz = 0.34f * (1.0f - v * 0.65f);
                    int c = (k & 1) ? 248 : 218;
                    box(p->tx + cosf(a) * rr, gy + v * h + 0.2f, p->tz + sinf(a) * rr, sz, h / 13.0f + 0.05f, sz, -a, c, c, c + 6);
                }
        }
    }
    bat_flush(); /* yari saydam katman */
    sceGuEnable(GU_BLEND); sceGuDepthMask(GU_TRUE);
    for (int i = 0; i < 4; i++) {
        FPil *p = &fbs.pil[i];
        if (!p->on) continue;
        if (p->stage < 2) { /* uyari: dis halka sabit, ic halka daralir */
            for (int k = 0; k < 16; k++) {
                float a = k * (PI / 8) + gt * 2;
                box_alpha = 210;
                box(p->tx + cosf(a) * 1.8f, gy + 0.08f, p->tz + sinf(a) * 1.8f, 0.2f, 0.05f, 0.09f, PI / 2 - a, 255, 80, 60);
                float r2 = 1.7f - fmodf(gt * 1.8f, 1.5f);
                box_alpha = 150;
                box(p->tx + cosf(a) * r2, gy + 0.06f, p->tz + sinf(a) * r2, 0.12f, 0.03f, 0.06f, PI / 2 - a, 255, 190, 120);
            }
        } else if (p->t < 0.5f) { /* carpma: sok dalgasi + toz */
            float q = p->t / 0.5f, R = 0.6f + q * 3.0f;
            box_alpha = (int)(200 * (1 - q));
            for (int k = 0; k < 20; k++) {
                float a = k * (PI / 10);
                box(p->tx + cosf(a) * R, gy + 0.2f, p->tz + sinf(a) * R, 0.35f, 0.2f * (1 - q) + 0.04f, 0.1f, PI / 2 - a, 255, 245, 225);
                if (!(k & 1)) box(p->tx + cosf(a) * R * 0.7f, gy + 0.3f + q * 1.2f, p->tz + sinf(a) * R * 0.7f, 0.2f, 0.2f, 0.2f, a, 165, 155, 140);
            }
        }
    }
    if (fbs.state == FS_FIGHT && fbs.atk == 2) { /* sac kamcisi: 3 telli orgu + hareket izi */
        int warn = fbs.at < 0.9f;
        for (int g = warn ? 0 : 3; g >= 0; g--) {
            float wa = fbs.wa - fbs.wdir * g * 0.11f, c = cosf(wa), sn_ = sinf(wa);
            box_alpha = g ? 90 - g * 22 : (warn ? 130 + (int)(90 * sinf(gt * 16)) : 255);
            for (int j = 0; j < (g ? 12 : 22); j++) {
                float v = j / (g ? 11.0f : 21.0f), r = 3.4f + v * 7.4f, sz = 0.3f * (1.0f - v * 0.6f);
                for (int k = 0; k < (g ? 1 : 3); k++) {
                    float a = j * 0.7f - gt * 10 + k * 2.094f, off = g ? 0 : cosf(a) * sz;
                    int col = (k == 1) ? 214 : 244;
                    box(hx + c * r - sn_ * off, gy + 0.55f + (g ? 0 : sinf(a) * sz), hz + sn_ * r + c * off, sz * 0.85f, sz * 0.85f, sz * 0.85f, -wa, col, warn ? 130 : col, warn ? 130 : col + 6);
                }
            }
        }
    }
    box_alpha = 255;
    bat_flush(); sceGuDepthMask(GU_FALSE); sceGuDisable(GU_BLEND);
    bat_flush(); baton = 0;
}
/* ---- zafer: gokten beyaz heykel + POLPORANEFLAND lunaparki. Isaret bloklari (yerin altinda) kayitla saklanir ---- */
#define PK_W 60
#define PK_D 36
/* Lunapark PORTALIN bulundugu dunya kenarina kurulur (4 kenardan hangisindeyse: kuzey / guney / bati / dogu); tabela hep dunyanin icine bakar.
 * Park yerel (u, v) hucrelerinde tasarlanir (u: 0..PK_W-1 soldan saga, v: 0..PK_D-1, giris v = PK_D-1 tarafinda).
 * pk_wx / pk_wz yerel hucreyi dunyaya cevirir; plk_x / plk_z parkin dunyadaki EN KUCUK kosesidir. */
static void plk_set(int x, int y, int z, u8 b) { if (y > 1 && y < WY - 1 && gb(x, y, z) != b) sb(x, y, z, b); }
static int pk_side(void) { /* 0 kuzey, 1 guney, 2 bati, 3 dogu: portala en yakin dunya kenari */
    if (!cave.on) return 0;
    int s = 0, m = cave.z, ds = WZ - 1 - cave.z, dw = cave.x, de = WX - 1 - cave.x;
    if (ds < m) { m = ds; s = 1; }
    if (dw < m) { m = dw; s = 2; }
    if (de < m) { s = 3; }
    return s;
}
static int pk_ex(int s) { return s < 2 ? PK_W : PK_D; } /* parkin dunyadaki x boyu */
static int pk_ez(int s) { return s < 2 ? PK_D : PK_W; } /* parkin dunyadaki z boyu */
static int pk_wx(int s, int u, int v) { return s == 0 ? plk_x + u : (s == 1 ? plk_x + PK_W - 1 - u : (s == 2 ? plk_x + v : plk_x + PK_D - 1 - v)); }
static int pk_wz(int s, int u, int v) { return s == 0 ? plk_z + v : (s == 1 ? plk_z + PK_D - 1 - v : (s == 2 ? plk_z + PK_W - 1 - u : plk_z + u)); }
static const float PK_YAW[4] = {0, PI, PI * 0.5f, -PI * 0.5f};
static void pk_pt(int s, float u, float v, float *X, float *Z) { /* yerel sayisal nokta -> dunya */
    switch (s) {
    case 0: *X = plk_x + u; *Z = plk_z + v; break;
    case 1: *X = plk_x + PK_W - u; *Z = plk_z + PK_D - v; break;
    case 2: *X = plk_x + v; *Z = plk_z + PK_W - u; break;
    default: *X = plk_x + PK_D - v; *Z = plk_z + u; break;
    }
}
static void pk_box(int s, float u, float y, float v, float hx, float hy, float hz, float yw, int r, int g, int b) {
    float X, Z; pk_pt(s, u, v, &X, &Z);
    box(X, y, Z, hx, hy, hz, yw + PK_YAW[s], r, g, b);
}
static void park_build(void) {
    int ps = pk_side(), ex = pk_ex(ps), ez = pk_ez(ps);
    int bx = 4, bz = 4, best = 1 << 30, bh = SEA + 2;
    int xa = 2, xb = WX - ex - 3, za = 2, zb = WZ - ez - 3, xs = 6, zs = 6; /* arama araligi: yalnizca portalin kenar seridi */
    if (ps == 0) { zb = 28; zs = 2; }
    else if (ps == 1) { za = WZ - ez - 28; zb = WZ - ez - 2; zs = 2; }
    else if (ps == 2) { xb = 28; xs = 2; }
    else { xa = WX - ex - 28; xb = WX - ex - 2; xs = 2; }
    for (int z0 = za; z0 <= zb; z0 += zs)
        for (int x0 = xa; x0 <= xb; x0 += xs) { /* en bos yer: yapi yok, arena ve dogus noktasi disinda, portala yakin */
            int sc = 0, sum = 0, n = 0;
            float nx = clampf(fbs.cx, x0, x0 + ex) - fbs.cx, nz = clampf(fbs.cz, z0, z0 + ez) - fbs.cz;
            if (nx * nx + nz * nz < 23 * 23) sc += 1000000;
            if (cave.on) {
                int cx0 = cave.x - 18, cx1 = cave.x + 18, cz0 = cave.z - 14, cz1 = cave.z + 26; /* portalin onu (kapi yamaci) */
                if (ps == 1) { cz0 = cave.z - 26; cz1 = cave.z + 14; }
                else if (ps == 2) { cx0 = cave.x - 14; cx1 = cave.x + 26; cz0 = cave.z - 18; cz1 = cave.z + 18; }
                else if (ps == 3) { cx0 = cave.x - 26; cx1 = cave.x + 14; cz0 = cave.z - 18; cz1 = cave.z + 18; }
                if (x0 < cx1 && x0 + ex > cx0 && z0 < cz1 && z0 + ez > cz0) sc += 2000000; /* portali ezme */
                sc += 2 * abs(ps < 2 ? x0 + ex / 2 - cave.x : z0 + ez / 2 - cave.z); /* kenar boyunca portala yakin olsun */
            }
            if (wspawnx > x0 - 4 && wspawnx < x0 + ex + 4 && wspawnz > z0 - 4 && wspawnz < z0 + ez + 4) sc += 100000;
            for (int z = z0; z < z0 + ez; z += 3)
                for (int x = x0; x < x0 + ex; x += 3) {
                    int y = topy[x + WX * z];
                    while (y > 1 && (gb(x, y, z) == LEAVES || gb(x, y, z) == LOG)) y--;
                    u8 b = gb(x, y, z);
                    if (!(b == GRASS || b == DIRT || b == STONE || b == SAND || b == GRAVEL || b == SNOW || b == SANDSTONE || is_water(b))) sc += 60;
                    int d = y - (SEA + 2); sc += d < 0 ? -d : d; sum += y; n++;
                }
            if (sc < best) { best = sc; bx = x0; bz = z0; bh = sum / n; }
        }
    plk_x = bx; plk_z = bz; /* pk_wx / pk_wz bunlara gore cevirir */
    int h = bh < SEA + 1 ? SEA + 1 : (bh > WY - 26 ? WY - 26 : bh);
#define PS(U, Y, V, B) plk_set(pk_wx(ps, (U), (V)), (Y), pk_wz(ps, (U), (V)), (B))
    for (int z = 0; z < PK_D; z++)
        for (int x = 0; x < PK_W; x++) {
            int wx = pk_wx(ps, x, z), wz = pk_wz(ps, x, z), edge = !x || !z || x == PK_W - 1 || z == PK_D - 1;
            for (int y = h + 1; y < WY - 1; y++) plk_set(wx, y, wz, AIR);
            plk_set(wx, h, wz, (x >= 27 && x <= 32) || (z >= 21 && z <= 23) ? SANDSTONE : GRASS);
            for (int y = h - 1; y > h - 12 && y > 1; y--) { u8 b = gb(wx, y, wz); if (b != AIR && !is_water(b)) break; plk_set(wx, y, wz, DIRT); }
            if (edge && !(z == PK_D - 1 && x >= 26 && x <= 33)) plk_set(wx, h + 1, wz, ((x + z) & 1) ? BRICK : SNOW);
        }
    static const int TN[3][2] = {{10, 27}, {30, 8}, {49, 27}};
    for (int t = 0; t < 3; t++) { /* cizgili cadirlar */
        for (int dz = -3; dz <= 3; dz++)
            for (int dx = -3; dx <= 3; dx++) {
                int r = abs(dx) > abs(dz) ? abs(dx) : abs(dz), u = TN[t][0] + dx, v = TN[t][1] + dz;
                if (r == 3 && abs(dx) == 3 && abs(dz) == 3) for (int y = 1; y <= 3; y++) PS(u, h + y, v, PLANKS);
                PS(u, h + 4 + (3 - r), v, ((dx + 3) & 1) ? BRICK : SNOW);
            }
        PS(TN[t][0], h + 8, TN[t][1], GLOW);
    }
    for (int x = 5; x < PK_W; x += 10) { /* fenerler */
        for (int y = 1; y <= 3; y++) PS(x, h + y, 20, SBRICK);
        PS(x, h + 4, 20, GLOW);
    }
    /* tabela: giris tarafinda (dunyanin icine bakar), girisin onunden bakinca soldan saga okunur (3x5 harfler) */
    static const char *const FONT[9] = {"111101111100100", "111101101101111", "100100100100111", "111101111110101", "111101111101101",
                                        "101111111101101", "111100111100111", "111100111100100", "110101101101110"};
    static const int WORD[14] = {0, 1, 2, 0, 1, 3, 4, 5, 6, 7, 2, 4, 5, 8}; /* POLPORANEFLAND */
    int tv = PK_D - 2;
    for (int x = 1; x <= 58; x++)
        for (int y = 7; y <= 13; y++) PS(x, h + y, tv, (y == 7 || y == 13) ? GOLDB : OBSID);
    for (int y = 1; y < 7; y++) { PS(1, h + y, tv, BRICK); PS(2, h + y, tv, BRICK); PS(57, h + y, tv, BRICK); PS(58, h + y, tv, BRICK); }
    for (int i = 0; i < 14; i++)
        for (int k = 0; k < 15; k++)
            if (FONT[WORD[i]][k] == '1') PS(2 + i * 4 + k % 3, h + 12 - k / 3, tv + 1, GLOW);
#undef PS
    plk_set(bx, h - 1, bz, GOLDB); plk_set(bx, h - 2, bz, GLOW); plk_set(bx, h - 3, bz, GOLDB); /* isaret (en kucuk kose) */
    plk_on = 1; plk_x = bx; plk_y = h; plk_z = bz; plk_beacon = 120.0f;
}
static int next_gold(int *i, int *x, int *y, int *z);
static void fb_reward(void) {
    plk_set(fbs.cx, fbs.g - 1, fbs.cz, GOLDB); plk_set(fbs.cx, fbs.g - 2, fbs.cz, GOLDB); plk_set(fbs.cx, fbs.g - 3, fbs.cz, GLOW);
    ws_on = 1; ws_t = 0; ex_scanned = 1;
    park_build();
    snd(SN_RUMBLE, 1.0f, 1.2f);
}
static void fb_extra_update(float dt) {
    if (!ex_scanned) { /* kayit yuklendi: isaretleri bul */
        ex_scanned = 1;
        int i = 0, x, y, z;
        while (next_gold(&i, &x, &y, &z)) {
            if (y < 2 || y >= WY - 2) continue;
            if (gb(x, y - 1, z) == GOLDB && gb(x, y - 2, z) == GLOW) { fbs.cx = x; fbs.g = y + 1; fbs.cz = z; fbs.state = FS_DONE; ws_on = 1; ws_t = 99; }
            if (gb(x, y - 1, z) == GLOW && gb(x, y - 2, z) == GOLDB) { plk_on = 1; plk_x = x; plk_y = y + 1; plk_z = z; }
        }
    }
    if (plk_on && cave.on) { /* park portalin kenarinda degilse eski yerindeki parki sok, portal kenarina kur */
        int ps = pk_side(), ex = pk_ex(ps), ez = pk_ez(ps);
        int wrong = ps == 0 ? plk_z > 28 : (ps == 1 ? plk_z < WZ - ez - 28 : (ps == 2 ? plk_x > 28 : plk_x < WX - ex - 28));
        if (wrong) {
            for (int z = 0; z < ez; z++)
                for (int x = 0; x < ex; x++)
                    for (int y = plk_y + 1; y <= plk_y + 24 && y < WY - 1; y++)
                        if (gb(plk_x + x, y, plk_z + z) != AIR) sb(plk_x + x, y, plk_z + z, AIR);
            for (int k = 1; k <= 3; k++) sb(plk_x, plk_y - k, plk_z, DIRT);
            park_build();
        }
    }
    if (ws_on) {
        float before = ws_t; ws_t += dt;
        if (before < 7.0f && ws_t >= 7.0f) { snd(SN_BOOM, 1.0f, 0.5f); fbs.shk = 1.0f; }
        if (ws_t >= 7.0f) founder_push();
        fbs.shake = ws_t < 8.0f && ws_t >= 7.0f ? 1.0f : 0;
    }
    if (plk_beacon > 0) plk_beacon -= dt;
    for (int i = 0; i < 26; i++) { /* dusen saclar: yerde kalir, yaklasinca toplanir */
        FDeb *d = &fbs.deb[i];
        if (!d->on) continue;
        float gy = fb_gy();
        d->vy -= 22.0f * dt; d->x += d->vx * dt; d->y += d->vy * dt; d->z += d->vz * dt;
        if (d->y - d->hy < gy) {
            d->y = gy + d->hy;
            d->vy = d->vy < -1.5f ? -d->vy * 0.25f : 0; d->vx *= 0.82f; d->vz *= 0.82f;
            float ox = d->x - fb_hx(), oz = d->z - fb_hz();
            if (fabsf(ox) < 4.0f && fabsf(oz) < 4.0f) { if (fabsf(ox) > fabsf(oz)) d->x = fb_hx() + (ox < 0 ? -4.3f : 4.3f); else d->z = fb_hz() + (oz < 0 ? -4.3f : 4.3f); }
        }
        float px = d->x - pl.x, pz = d->z - pl.z;
        if (d->life < 598.0f && px * px + pz * pz < 3.0f && fabsf(d->y - pl.y) < 2.5f && add_item(KHAIR, i < 6 ? 4 : 1) == 0) { d->on = 0; snd(SN_CLOTH, 0.8f, 1.6f); }
        d->life -= dt;
        if (d->life <= 0) d->on = 0;
    }
}
static void draw_founder(void) {
    draw_founder_boss();
    draw_sd();
    draw_yt();
    if (cur_dim != 1 || !reborn) return;
    baton = 1;
    for (int i = 0; i < 26; i++) {
        FDeb *d = &fbs.deb[i];
        if (d->on) box(d->x, d->y, d->z, d->hx, d->hy * 0.6f, d->hz, i * 1.3f, 236, 236, 242);
    }
    if (ws_on && in_view(fb_hx(), fb_gy() + 9.0f, fb_hz(), 50.0f)) {
        if (!fm_built) fm_build();
        float q = 1.0f - clampf(ws_t / 7.0f, 0, 1);
        fm_white = 1; fm_draw(fb_hx(), fb_gy() + 60.0f * q * q, fb_hz(), 1, -1.0f); fm_white = 0;
    }
    int ps = pk_side(); float pcx, pcz; pk_pt(ps, 30.0f, 18.0f, &pcx, &pcz);
    if (plk_on && in_view(pcx, plk_y + 8.0f, pcz, 40.0f)) {
        float fx = 14.0f, fy = plk_y + 12.5f, fz = 11.0f; /* donme dolap */
        for (int k = 0; k < 28; k++) { float a = k * (PI / 14) + gt * 0.35f; pk_box(ps, fx + cosf(a) * 9, fy + sinf(a) * 9, fz, 0.6f, 0.6f, 0.3f, 0, 220, 60, 70); }
        for (int k = 0; k < 8; k++) {
            float a = k * (PI / 4) + gt * 0.35f, c = cosf(a), sn_ = sinf(a);
            for (int j = 2; j < 9; j += 2) pk_box(ps, fx + c * j, fy + sn_ * j, fz, 0.28f, 0.28f, 0.18f, 0, 235, 235, 240);
            pk_box(ps, fx + c * 9, fy + sn_ * 9 - 1.1f, fz, 0.9f, 0.6f, 0.8f, 0, (k & 1) ? 250 : 70, (k & 2) ? 200 : 110, (k & 1) ? 60 : 230);
        }
        for (int s = -1; s <= 1; s += 2)
            for (int j = 0; j < 12; j++) pk_box(ps, fx + s * (6.0f - j * 0.52f), plk_y + 1.5f + j, fz - 0.9f, 0.4f, 0.6f, 0.4f, 0, 130, 130, 145);
        float cx = 45.0f, cz = 11.0f, by = plk_y + 1.0f; /* atlikarinca */
        pk_box(ps, cx, by + 0.25f, cz, 5.2f, 0.25f, 5.2f, gt * 0.8f, 200, 150, 90);
        pk_box(ps, cx, by + 3.0f, cz, 0.6f, 3.0f, 0.6f, gt * 0.8f, 250, 210, 80);
        for (int j = 0; j < 4; j++) pk_box(ps, cx, by + 5.6f + j * 0.5f, cz, 5.4f - j * 1.4f, 0.25f, 5.4f - j * 1.4f, gt * 0.8f, 230, (j & 1) ? 235 : 60, (j & 1) ? 235 : 90);
        for (int k = 0; k < 6; k++) {
            float a = k * (PI / 3) + gt * 0.8f, x = cx + cosf(a) * 4, z = cz + sinf(a) * 4, y = by + 2.0f + sinf(gt * 3 + k * 2) * 0.6f;
            pk_box(ps, x, by + 3.0f, z, 0.08f, 2.5f, 0.08f, 0, 240, 240, 240);
            pk_box(ps, x, y, z, 0.3f, 0.45f, 0.8f, -a, (k & 1) ? 245 : 120, (k & 1) ? 245 : 80, (k & 1) ? 250 : 50);
            pk_box(ps, x - sinf(a) * 0.8f, y + 0.6f, z + cosf(a) * 0.8f, 0.2f, 0.35f, 0.25f, -a, 225, 225, 230);
        }
    }
    bat_flush();
    if (plk_on && plk_beacon > 0) { /* yeni acilan parkin yerini gosteren isik sutunu */
        sceGuEnable(GU_BLEND); sceGuDepthMask(GU_TRUE); box_alpha = 90;
        pk_box(ps, 30.0f, plk_y + 40.0f, 18.0f, 1.2f, 30.0f, 1.2f, gt, 255, 220, 90);
        box_alpha = 255; bat_flush(); sceGuDepthMask(GU_FALSE); sceGuDisable(GU_BLEND);
    }
    baton = 0;
}
/* ---- COL SUNAGI ve COL DUNYASI ---- */
static const int DZP[4][3] = {{-6, 2, 5}, {5, 2, 5}, {-6, -4, 7}, {5, -4, 7}}; /* sutun: x, z (2x2 kose), yukseklik */
static void dz_altar(int ax, int g, int az, int raw, int open) {
#define DS(X, Y, Z, B) do { if (raw) wset(X, Y, Z, B); else sb(X, Y, Z, B); } while (0)
    for (int dz = -7; dz <= 6; dz++)
        for (int dx = -8; dx <= 8; dx++) {
            int x = abs(dx), z = abs(dz);
            u8 f = SAND;
            if (x <= 7 && z <= 5) { /* ic ice desenli zemin */
                int r = x > z ? x : z;
                f = (x == 7 || z == 5) ? (((dx + dz) & 1) ? SBRICK : SAND) : (r == 4 ? SBRICK : (r == 2 ? MOSS : SANDSTONE));
                if ((x == z && x >= 2 && x <= 4) || (!dx && z >= 2) || (!dz && x >= 2)) f = SBRICK;
                if (x == 4 && z == 4) f = GOLDB;
            }
            for (int y = g + 1; y <= g + 13; y++) DS(ax + dx, y, az + dz, AIR);
            DS(ax + dx, g, az + dz, f);
            for (int y = g - 1; y >= g - 6; y--) DS(ax + dx, y, az + dz, SANDSTONE);
        }
    for (int i = 0; i < 4; i++) /* kalin, yipranmis dikili taslar */
        for (int k = 0; k < 4; k++) {
            int h = DZP[i][2], top = h - ((i == 3 && k == 1) ? 3 : ((i == 0 && k == 2) ? 1 : 0)); /* kirik koseler */
            for (int y = 1; y <= top; y++) {
                u8 b = y == 1 ? SBRICK : (y == h - 1 ? GOLDB : (y == h ? SBRICK : ((y * 3 + k + i) % 7 == 0 ? MOSS : ROCK)));
                DS(ax + DZP[i][0] + (k & 1), g + y, az + DZP[i][1] + (k >> 1), b);
            }
        }
    static const int WALL[11] = {2, 3, 1, 0, 1, 0, 0, 2, 4, 3, 1}; /* arkada yikik duvar */
    for (int i = 0; i < 11; i++) for (int y = 1; y <= WALL[i]; y++) DS(ax - 5 + i, g + y, az - 6, (i + y) % 4 ? SANDSTONE : SBRICK);
    for (int i = 0; i < 4; i++) DS(ax + 8, g + 1, az - 2 + i, i == 2 ? SBRICK : ROCK); /* devrilmis sutun */
    DS(ax - 8, g + 1, az, ROCK); DS(ax - 8, g + 1, az - 1, SBRICK); DS(ax - 8, g + 2, az - 1, ROCK); DS(ax - 7, g + 1, az + 5, SANDSTONE);
    for (int s = -3; s <= 3; s += 6) { DS(ax + s, g + 1, az + 5, SBRICK); DS(ax + s, g + 2, az + 5, GLOW); } /* giris fenerleri */
    DS(ax - 1, g, az, CRYOBS); DS(ax + 1, g, az, CRYOBS); DS(ax, g, az - 1, OBSID); DS(ax, g, az + 1, OBSID);
    DS(ax, g, az, open ? GLOW : CRYOBS);
    DS(ax, g - 2, az, GLOW); DS(ax, g - 3, az, GOLDB); DS(ax, g - 4, az, GLOW); DS(ax, g - 5, az, BRICK); /* isaret + surum */
#undef DS
}
/* dunyada sonraki GOLDB: isaret aramak icin tum hucreleri tek tek gezmekten cok daha hizli */
static int next_gold(int *i, int *x, int *y, int *z) {
    const u8 *p = *i < NW ? memchr(world + *i, GOLDB, NW - *i) : NULL;
    if (!p) return 0;
    int k = (int)(p - world); *i = k + 1;
    *x = k % WX; *z = (k / WX) % WZ; *y = k / (WX * WZ);
    return 1;
}
static int dz_find(void) {
    int i = 0, x, y, z;
    while (next_gold(&i, &x, &y, &z)) {
        if (x < 9 || x >= WX - 9 || z < 8 || z >= WZ - 8 || y < 6 || y >= WY - 14) continue;
        if (gb(x, y + 1, z) != GLOW || gb(x, y - 1, z) != GLOW) continue;
        dz_on = 1; dz_x = x; dz_y = y + 3; dz_z = z; dz_t = 99;
        if (gb(x, y - 2, z) != BRICK) dz_altar(x, y + 3, z, 0, gb(x, y + 3, z) == GLOW); /* eski sunagi yenile */
        return 1;
    }
    return 0;
}
static int dz_sand_y(int x, int z) { /* kumlu col sutunuysa yuzey yuksekligi, degilse 0 */
    int y = topy[x + WX * z];
    while (y > 1 && gb(x, y, z) == CACTUS) y--;
    return (y > SEA + 1 && y < WY - 14 && gb(x, y, z) == SAND) ? y : 0;
}
static void dz_place_overworld(void) { /* en buyuk col bolgesinin tam ortasi */
    static u8 seen[WX * WZ]; static unsigned short q[WX * WZ];
    memset(seen, 0, sizeof(seen));
    int best = 0, bx = WX / 2, bz = WZ / 2;
    for (int s = 0; s < WX * WZ; s++) {
        if (seen[s] || !dz_sand_y(s % WX, s / WX)) continue;
        int head = 0, n = 1; long sx = 0, sz = 0; q[0] = s; seen[s] = 1;
        while (head < n) {
            int c = q[head++], x = c % WX, z = c / WX; sx += x; sz += z;
            for (int d = 0; d < 4; d++) {
                int nx = x + HD[d][0], nz = z + HD[d][1];
                if (nx < 0 || nz < 0 || nx >= WX || nz >= WZ || seen[nx + WX * nz] || !dz_sand_y(nx, nz)) continue;
                seen[nx + WX * nz] = 1; q[n++] = nx + WX * nz;
            }
        }
        if (n <= best) continue;
        best = n;
        int cx = sx / n, cz = sz / n, bd = 1 << 30;
        for (int k = 0; k < n; k++) {
            int dx = q[k] % WX - cx, dz = q[k] / WX - cz;
            if (dx * dx + dz * dz < bd) { bd = dx * dx + dz * dz; bx = q[k] % WX; bz = q[k] / WX; }
        }
    }
    bx = bx < 10 ? 10 : (bx > WX - 11 ? WX - 11 : bx); bz = bz < 9 ? 9 : (bz > WZ - 10 ? WZ - 10 : bz);
    int g = dz_sand_y(bx, bz);
    if (!g) g = SEA + 3;
    dz_altar(bx, g, bz, 0, 0);
    dz_on = 1; dz_x = bx; dz_y = g; dz_z = bz; dz_t = 99;
}
static void dz_fill(int x0, int y0, int z0, int x1, int y1, int z1, u8 b) {
    for (int y = y0; y <= y1; y++) for (int z = z0; z <= z1; z++) for (int x = x0; x <= x1; x++)
        if (x > 0 && z > 0 && x < WX - 1 && z < WZ - 1 && y > 1 && y < WY - 1) wset(x, y, z, b);
}
static int dz_h(int x, int z) {
    float a = (seed % 628) * 0.01f;
    float h = 2.2f * sinf(x * 0.07f + a) * cosf(z * 0.055f + a * 2) + 1.2f * sinf((x + z) * 0.11f + a);
    float hill = sinf(x * 0.05f + 1.0f) * sinf(z * 0.047f + 2.0f);
    if (hill > 0.35f) h += (hill - 0.35f) * 13.0f; /* arkada yukselen buyuk kumullar */
    float dx = x - WX / 2, dz = z - WZ / 2, k = clampf((sqrtf(dx * dx + dz * dz) - 11.0f) / 18.0f, 0, 1); /* sunak cevresi duz */
    return SEA + 11 + (int)floorf(h * k + 0.5f);
}
/* yapi yerel koordinati: d = on yuzun baktigi yon (+1 / -1) */
static void dz_part(int x, int z, int d, int x0, int y0, int z0, int x1, int y1, int z1, u8 b) {
    int a = z + z0 * d, c = z + z1 * d;
    dz_fill(x + x0, y0, a < c ? a : c, x + x1, y1, a < c ? c : a, b);
}
#define DP(x0, y0, z0, x1, y1, z1, b) dz_part(x, z, d, x0, y0, z0, x1, y1, z1, b)
static void dz_drift(int x, int z, int d, int half, int lz, int gap) { /* duvar dibine yigilan kum */
    for (int i = -half; i <= half; i++)
        for (int j = 0; j < 4; j++) {
            if (abs(i) <= gap) continue;
            int wx = x + i, wz = z + (lz + j) * d;
            if (wx < 1 || wz < 1 || wx >= WX - 1 || wz >= WZ - 1) continue;
            int top = dz_h(x, z) + 3 - j + (int)floorf(sinf(i * 0.6f) + 0.5f);
            for (int y = dz_h(wx, wz) + 1; y <= top; y++) if (!world[IDX(wx, y, wz)]) wset(wx, y, wz, SAND);
        }
}
static void dz_temple(int x, int z, int d, int *chests_left) {
    int g = dz_h(x, z);
    DP(-5, g - 4, -4, 5, g + 7, 4, SANDSTONE);
    DP(-4, g + 1, -3, 4, g + 6, 3, AIR);
    DP(-2, g + 1, 4, 2, g + 3, 4, AIR); DP(-1, g + 4, 4, 1, g + 5, 4, AIR); /* buyuk karanlik kapi */
    DP(-4, g + 1, -4, 4, g + 5, -4, DARKROCK);
    for (int l = 0; l < 6; l++) { /* ucgen cati */
        DP(-6 + l, g + 8 + l, -5, 6 - l, g + 8 + l, 5, SANDSTONE);
        DP(-6 + l, g + 8 + l, 5, -6 + l, g + 8 + l, 5, PLANKS); DP(6 - l, g + 8 + l, 5, 6 - l, g + 8 + l, 5, PLANKS);
    }
    DP(0, g + 9, 5, 0, g + 10, 5, DARKROCK);
    for (int s = -1; s <= 1; s += 2) { /* yan kuleler, yuvarlak pencereli */
        int c = s * 8;
        DP(c - 2, g - 4, 1, c + 2, g + 9, 5, SANDSTONE);
        DP(c - 2, g + 10, 1, c + 2, g + 10, 5, PLANKS);
        for (int i = -2; i <= 2; i += 2) DP(c + i, g + 11, 5, c + i, g + 11, 5, SANDSTONE);
        DP(c - 1, g + 7, 5, c + 1, g + 7, 5, DARKROCK); DP(c, g + 6, 5, c, g + 8, 5, DARKROCK);
    }
    DP(0, g + 1, -2, 0, g + 1, -2, GOLDB);
    DP(-4, g + 3, 0, -4, g + 3, 0, GLOW); DP(4, g + 3, 0, 4, g + 3, 0, GLOW);
    if (*chests_left > 0) { gen_chest(x - 2, g + 1, z - 2 * d, 0); (*chests_left)--; }
    dz_drift(x, z, d, 11, 6, 2);
}
/* sink: 6 = yalnizca cati gorunur, 3 = yari gomulu, 9 = tamamen kumun altinda */
static void dz_house(int x, int z, int d, int sink, int *chests_left) {
    int g = dz_h(x, z), b = g - sink;
    DP(-4, b, -3, 4, b + 6, 3, SANDSTONE);
    DP(-3, b + 1, -2, 3, b + 5, 2, AIR);
    DP(-3, b, -2, 3, b, 2, PLANKS);
    for (int l = 0; l < 5; l++) {
        DP(-5 + l, b + 7 + l, -4, 5 - l, b + 7 + l, 4, l == 4 ? PLANKS : SANDSTONE);
        for (int s = -1; s <= 1; s += 2) DP(s * (5 - l), b + 7 + l, -4, s * (5 - l), b + 7 + l, 4, PLANKS);
    }
    DP(-1, b + 8, 4, 1, b + 9, 4, DARKROCK); /* cati penceresi */
    DP(-1, b + 1, 3, 0, b + 3, 3, AIR);      /* kapi: gomulu kismi kumla dolu */
    for (int y = b + 1; y <= b + 3 && y <= g; y++) DP(-1, y, 3, 0, y, 3, SAND);
    DP(2, b + 3, 3, 2, b + 4, 3, DARKROCK);
    DP(-3, b + 1, -2, -2, b + 1, -2, BOOKS);
    if (*chests_left > 0) { gen_chest(x + 2, b + 1, z - d, 0); (*chests_left)--; }
}
/* kuma yan yatmis dev heykel: yuzlu bas + incelerek uzanan govde + golge. m: govdenin yonu */
static void dz_fallen(int x, int z, int d, int m) {
    int g = dz_h(x, z);
    for (int i = -3; i <= 14; i++) {
        int h = i <= 3 ? ((i == -3 || i == 3) ? 4 : 6) : (6 - (i - 3) / 2); /* bas -> kuyruk */
        int w = i <= 3 ? 2 : (i < 9 ? 2 : (i < 12 ? 1 : 0));
        int lift = i > 3 ? 0 : 1;
        if (i == 4) h = 3; /* boyun */
        DP(i * m, g - 2, -w, i * m, g + h - 2 + lift, w, ROCK);
        if (i >= -2) DP(i * m, g, w + 1, i * m + m, g, w + 2, DARKROCK); /* golge */
    }
    DP(-2, g + 3, 3, -1, g + 3, 3, DARKROCK); DP(1, g + 3, 3, 2, g + 3, 3, DARKROCK); /* gozler */
    DP(0, g + 1, 3, 0, g + 3, 3, ROCK);                                             /* burun */
    DP(-1, g, 3, 1, g, 3, DARKROCK);                                                /* agiz */
    DP(-2, g + 4, 3, 2, g + 4, 3, SBRICK);                                          /* alin */
}
static void dz_head(int x, int z, int d) { /* goguse kadar gomulu dikili bas */
    int g = dz_h(x, z);
    DP(-2, g - 3, -2, 2, g + 6, 1, ROCK);
    DP(-3, g + 6, -2, 3, g + 7, 1, SBRICK);
    DP(-2, g + 4, 1, -1, g + 4, 1, DARKROCK); DP(1, g + 4, 1, 2, g + 4, 1, DARKROCK);
    DP(0, g + 2, 2, 0, g + 4, 2, ROCK); DP(-1, g + 1, 1, 1, g + 1, 1, DARKROCK);
    DP(-3, g + 2, -1, -3, g + 4, -1, ROCK); DP(3, g + 2, -1, 3, g + 4, -1, ROCK);
}
static void dz_columns(int x, int z, int d) { /* kirik sutunlar ve devrilmis parca */
    int g = dz_h(x, z);
    static const int H[4] = {7, 4, 8, 3};
    for (int i = 0; i < 4; i++) {
        int c = -6 + i * 4;
        DP(c, g - 2, 0, c + 1, g + H[i], 1, SANDSTONE);
        if (H[i] > 5) DP(c - 1, g + H[i] + 1, -1, c + 2, g + H[i] + 1, 2, SBRICK);
    }
    DP(-4, g, 4, 3, g + 1, 5, SBRICK);
}
static void dz_dog(int x, int z, int d) { /* oturan kopek heykeli */
    int g = dz_h(x, z);
    DP(-3, g - 2, -5, 3, g + 4, -1, SANDSTONE);                                      /* arka govde */
    DP(-2, g - 2, 0, 2, g + 7, 1, SANDSTONE);                                        /* gogus */
    for (int s = -1; s <= 1; s += 2) {
        DP(s * 2, g - 2, 2, s * 2, g + 4, 3, SANDSTONE); DP(s * 2, g + 1, 4, s * 2, g + 1, 4, SBRICK); /* on bacak, pati */
        DP(s * 3, g + 8, 0, s * 3, g + 11, 1, PLANKS);                               /* sarkik kulak */
    }
    DP(-2, g + 8, -1, 2, g + 11, 2, SANDSTONE);                                      /* bas */
    DP(-1, g + 8, 3, 1, g + 9, 5, SANDSTONE); DP(0, g + 9, 6, 0, g + 9, 6, OBSID);   /* burun */
    DP(-1, g + 10, 2, -1, g + 10, 2, OBSID); DP(1, g + 10, 2, 1, g + 10, 2, OBSID);  /* gozler */
    DP(-2, g + 7, -1, 2, g + 7, 2, GOLDB);                                           /* tasma */
    DP(3, g + 1, -5, 4, g + 2, -5, SANDSTONE); DP(4, g + 3, -5, 4, g + 5, -5, SANDSTONE); /* kuyruk */
}
static void dz_cat(int x, int z, int d) { /* kara kedi silueti */
    int g = dz_h(x, z);
    DP(-3, g - 1, -2, 3, g + 3, 0, OBSID); DP(-2, g + 4, -2, 2, g + 6, 0, OBSID); DP(-1, g + 7, -1, 1, g + 7, 0, OBSID);
    DP(-2, g + 8, -1, 2, g + 11, 0, OBSID);                                          /* bas */
    for (int s = -1; s <= 1; s += 2) {
        DP(s, g + 12, -1, s * 2, g + 12, 0, OBSID); DP(s * 2, g + 13, -1, s * 2, g + 13, 0, OBSID); /* sivri kulaklar */
        DP(s, g + 10, 0, s, g + 10, 0, GLOW);                                        /* parlayan gozler */
        DP(s, g - 1, 1, s, g + 2, 1, OBSID);                                         /* patiler */
    }
    DP(-2, g + 7, 0, 2, g + 7, 0, GOLDB);
    DP(4, g + 1, -1, 6, g + 1, -1, OBSID); DP(6, g + 2, -1, 6, g + 5, -1, OBSID); DP(5, g + 6, -1, 5, g + 6, -1, OBSID); /* kivrik kuyruk */
}
static void dz_arm(int x, int z, int d) { /* kumdan cikan kirik dev kol ve el */
    int g = dz_h(x, z);
    for (int i = 0; i < 10; i++) DP(-5 + i / 2, g - 3 + i, -1, -3 + i / 2, g - 3 + i, 1, ROCK); /* on kol */
    DP(-2, g + 7, -1, 3, g + 9, 1, ROCK);                                            /* avuc */
    static const int F[4] = {5, 6, 4, 1};                                            /* son parmak kirik */
    for (int i = 0; i < 4; i++) { DP(-2 + i * 2 - (i == 3), g + 10, 0, -2 + i * 2 - (i == 3), g + 9 + F[i], 0, ROCK); }
    DP(-4, g + 7, 0, -3, g + 8, 0, ROCK); DP(-5, g + 9, 0, -4, g + 11, 0, ROCK);     /* bas parmak */
    DP(-1, g + 6, -1, 2, g + 6, 1, GOLDB);                                           /* bileklik */
    DP(7, g, 2, 10, g + 1, 3, ROCK); DP(6, g + 1, -3, 7, g + 1, -2, ROCK);           /* kopan parcalar */
}
static void dz_dino(int x, int z, int d) { /* dinozor iskeleti: kafatasi, omurga, kaburgalar, kuyruk */
    int g = dz_h(x, z);
    static const int RZ[7] = {1, 2, 3, 4, 4, 4, 3}, RY[7] = {6, 6, 5, 4, 3, 2, 1};
    DP(-6, g + 6, 0, 6, g + 6, 0, WOOL);
    for (int i = -6; i <= 6; i += 3) {
        DP(i, g + 7, 0, i, g + 7, 0, WOOL);
        for (int k = 0; k < 7; k++) for (int s = -1; s <= 1; s += 2) DP(i, g + RY[k], s * RZ[k], i, g + RY[k], s * RZ[k], WOOL);
    }
    for (int i = 7; i <= 13; i++) DP(i, g + 13 - i, 0, i, g + 13 - i + 1, 0, WOOL);  /* kuyruk kuma iner */
    DP(-8, g + 5, 0, -7, g + 6, 0, WOOL);                                            /* boyun */
    DP(-13, g + 3, -2, -9, g + 6, 2, WOOL);                                          /* kafatasi */
    DP(-11, g + 5, -2, -10, g + 5, 2, AIR); DP(-11, g + 5, -1, -10, g + 5, 1, DARKROCK); /* goz cukurlari */
    DP(-15, g + 3, -1, -14, g + 4, 1, WOOL);                                         /* ust cene */
    DP(-14, g, -1, -9, g, 1, WOOL);                                                  /* alt cene */
    for (int i = -14; i <= -10; i += 2) for (int s = -1; s <= 1; s += 2) { DP(i, g + 1, s, i, g + 1, s, WOOL); DP(i, g + 2, s, i, g + 2, s, WOOL); } /* disler */
    Chest *bc = chest_new(x, g + 1, z); /* kaburgalarin ortasinda KUM DINOZORU sandigi: acmaya calisinca boss uyanir */
    if (bc) { memset(bc->s, 0, sizeof(bc->s)); wset(x, g + 1, z, CHEST + 2); }
}
static void dz_sword(int x, int z, int d) { /* kuma saplanmis dev kilic */
    int g = dz_h(x, z);
    DP(-1, g - 3, 0, 1, g + 9, 0, SBRICK); DP(0, g - 3, 0, 0, g + 9, 0, ROCK);
    DP(-4, g + 10, -1, 4, g + 10, 1, GOLDB);
    DP(0, g + 11, 0, 0, g + 14, 0, PLANKS); DP(-1, g + 15, 0, 1, g + 16, 0, GOLDB);
}
#undef DP
/* ---- COL DUNYASI yapi yerlesimi ----
 * Her turun adedi aralik icinde rastgele secilir; yerler butun haritaya rastgele dagilir ve birbirinden UZAK secilir.
 * TAPINAK (ucgen catili) 2-5 | KOPEK 1 | KEDI 1 | KILIC 2-4 | diger heykeller (dino, bas, kol, yatik heykel, sutunlar) her biri 2-4 | ev 3-5 */
enum { DS_TEMPLE, DS_DOG, DS_CAT, DS_SWORD, DS_DINO, DS_HEAD, DS_ARM, DS_FALLEN, DS_COLUMNS, DS_HOUSE, DS_NTYPE };
static const unsigned char DS_MIN[DS_NTYPE] = {2, 1, 1, 2, 2, 2, 2, 2, 2, 3};
static const unsigned char DS_MAX[DS_NTYPE] = {5, 1, 1, 4, 4, 4, 4, 4, 4, 5};
#define DS_MAXN 48
static int ds_n, ds_x[DS_MAXN], ds_z[DS_MAXN], ds_t[DS_MAXN];
static void ds_plan(int mx, int mz) { /* her yapi icin 200 rastgele aday: onceki yapilara en uzak olan secilir */
    ds_n = 0;
    for (int t = 0; t < DS_NTYPE; t++) {
        int n = DS_MIN[t] + (int)(rnd() % (unsigned)(DS_MAX[t] - DS_MIN[t] + 1));
        for (int i = 0; i < n && ds_n < DS_MAXN; i++) {
            int bx = 0, bz = 0; float best = -1;
            for (int c = 0; c < 200; c++) {
                int x = 18 + (int)(rnd() % (unsigned)(WX - 36)), z = 18 + (int)(rnd() % (unsigned)(WZ - 36));
                if ((x - mx) * (x - mx) + (z - mz) * (z - mz) < 30 * 30) continue; /* sunagin cevresi bos */
                float score = 1e9f;
                for (int j = 0; j < ds_n; j++) {
                    float dx = (float)(x - ds_x[j]), dz = (float)(z - ds_z[j]), dd = sqrtf(dx * dx + dz * dz);
                    if (ds_t[j] != t) dd *= 1.6f; /* ayni turdekiler birbirinden daha uzak dursun */
                    if (dd < score) score = dd;
                }
                if (score > best) { best = score; bx = x; bz = z; }
            }
            if (best < 0) continue;
            ds_x[ds_n] = bx; ds_z[ds_n] = bz; ds_t[ds_n] = t; ds_n++;
        }
    }
}
static void gen_desert(void) {
    u8 *kw = world; int kd = cur_dim, left = 24;
    world = worlds[3]; cur_dim = 4;
    for (int i = 0; i < MAXCHEST; i++) if (chests[i].used && chests[i].dim == 4) memset(&chests[i], 0, sizeof(Chest));
    memset(world, 0, NW);
    for (int z = 0; z < WZ; z++)
        for (int x = 0; x < WX; x++) {
            int h = dz_h(x, z);
            for (int y = 0; y <= h; y++) wset(x, y, z, y == 0 ? BEDROCK : (y < h - 18 ? STONE : (y < h - 13 ? SANDSTONE : SAND)));
        }
    int mx = WX / 2, mz = WZ / 2;
    ds_plan(mx, mz);
    for (int i = 0; i < ds_n; i++) {
        int x = ds_x[i], z = ds_z[i], d = z < mz ? 1 : -1; /* yapilarin on yuzu sunaga bakar */
        switch (ds_t[i]) {
        case DS_TEMPLE: dz_temple(x, z, d, &left); break;
        case DS_DOG: dz_dog(x, z, d); break;
        case DS_CAT: dz_cat(x, z, d); break;
        case DS_SWORD: dz_sword(x, z, d); break;
        case DS_DINO: dz_dino(x, z, d); break;
        case DS_HEAD: dz_head(x, z, d); break;
        case DS_ARM: dz_arm(x, z, d); break;
        case DS_FALLEN: dz_fallen(x - 5, z, d, 1); break;
        case DS_COLUMNS: dz_columns(x, z, d); dz_house(x, z - 9 * d, d, 9, &left); break; /* altinda gizli ev */
        default: dz_house(x, z, d, (i & 1) ? 6 : 3, &left); break;
        }
    }
    for (int i = 0; i < 54; i++) { /* ara bosluklar: kucuk tas parcalari ve kaktusler */
        int x = 4 + rnd() % (WX - 8), z = 4 + rnd() % (WZ - 8), h = dz_h(x, z);
        if ((abs(x - mx) < 12 && abs(z - mz) < 12) || world[IDX(x, h + 1, z)] || world[IDX(x, h, z)] != SAND) continue;
        int n = 2 + rnd() % 3;
        for (int k = 1; k <= n; k++) wset(x, h + k, z, (i % 3) ? CACTUS : ROCK);
    }
    dz_altar(mx, SEA + 11, mz, 1, 1); /* donus sunagi */
    wset(1, 0, 0, GLOW); /* surum isareti */
    world = kw; cur_dim = kd;
}
static void dz_travel(void) {
    int to = cur_dim == 4 ? 0 : 4;
    if (to == 4 && (worlds[3][0] != BEDROCK || worlds[3][IDX(1, 0, 0)] != GLOW)) gen_desert();
    change_dim(to);
    dz_scanned = 1;
    if (dz_find()) { pl.x = dz_x + 0.5f; pl.y = dz_y + 1.0f; pl.z = dz_z + 4.5f; }
    else { pl.x = wspawnx; pl.y = wspawny; pl.z = wspawnz; }
    pl.vx = pl.vy = pl.vz = 0; pitch = 0; if (to == 4) yaw = PI; /* manzaraya bak */
    dz_latch = 1; dz_pt = 0; fade_in = 1.0f;
    sayw(to == 4 ? "COL DUNYASI..." : "YERYUZUNE DONDUN");
}
static void dz_update(float dt) {
    if ((cur_dim != 0 && cur_dim != 4) || mtn) return;
    if (cur_dim == 4 && world[IDX(2, 0, 0)] != CRYOBS) req_build();
    if (!dz_scanned) { dz_scanned = 1; if (!dz_find() && cur_dim == 0) dz_place_overworld(); }
    if (!dz_on || gb(dz_x, dz_y, dz_z) != GLOW) return;
    dz_t += dt;
    int in = dz_t >= 4.0f && fabsf(pl.x - dz_x - 0.5f) < 1.5f && fabsf(pl.z - dz_z - 0.5f) < 0.8f && pl.y > dz_y && pl.y < dz_y + 4.5f;
    if (!in) { dz_latch = 0; dz_pt = 0; }
    else if (!dz_latch) { if (dz_pt == 0) snd(SN_PORTAL, 1.0f, 1.2f); dz_pt += dt; if (dz_pt >= 1.2f) dz_travel(); }
}
static void dz_gem(float x, float y, float z, float s, float rot, int lit) { /* iki ucu sivri kristal */
    for (int k = -3; k <= 3; k++) {
        float w = s * (1.0f - abs(k) * 0.27f);
        box(x, y + k * s * 0.42f, z, w, s * 0.22f, w, rot, lit ? 170 + k * 18 : 90 + k * 8, lit ? 255 : 150 + k * 10, lit ? 70 + k * 20 : 60);
    }
}
static void dz_draw(void) {
    if ((cur_dim != 0 && cur_dim != 4) || mtn || !dz_on || !in_view(dz_x + 0.5f, dz_y + 5.0f, dz_z + 0.5f, 13.0f)) return;
    int open = gb(dz_x, dz_y, dz_z) == GLOW;
    float cx = dz_x + 0.5f, cz = dz_z + 0.5f, g = dz_y + 1.0f, ay = g + 9.0f, py = g + 2.6f;
    float u = open ? clampf(dz_t / 2.0f, 0, 1) : 0, gr = open ? sm(clampf((dz_t - 2.0f) / 2.0f, 0, 1)) : 0;
    float tip[4][3];
    float ex = cam.ex - cx, ez = cam.ez - cz;
    int far_ = ex * ex + ez * ez > 24.0f * 24.0f; /* uzakta yari ayrinti */
    int nb = far_ ? 9 : 18, na = far_ ? 8 : 14, nr = far_ ? 16 : 28;
    baton = 1;
    for (int i = 0; i < 4; i++) {
        float x = dz_x + DZP[i][0] + 1.0f, z = dz_z + DZP[i][1] + 1.0f, h = (float)DZP[i][2];
        float y = g + h + 1.0f + sinf(gt * 1.6f + i * 1.5f) * 0.18f;
        tip[i][0] = x; tip[i][1] = y; tip[i][2] = z;
        dz_gem(x, y, z, 0.38f, gt * (open ? 2.5f : 0.6f) + i, open);
        for (int j = 0; j < 4; j++) { /* on yuzdeki parlayan runler */
            float p = open ? 0.6f + 0.4f * sinf(gt * 5 - j) : 0.35f;
            box(x + ((j & 1) ? 0.18f : -0.18f), g + 1.4f + j * (h - 3.0f) / 3.0f, z + 1.03f, (j & 1) ? 0.12f : 0.34f, 0.09f, 0.03f, 0, (int)(190 * p), (int)(255 * p), (int)(80 * p));
        }
        if (!open) continue;
        for (int j = 0; j <= (int)(nb * u); j++) { /* cift sarmal isin */
            float v = j / (float)nb, a = gt * 9 - j * 0.9f, bx = lerp(x, cx, v), by = lerp(y, ay, v), bz = lerp(z, cz, v);
            box(bx, by, bz, 0.17f, 0.17f, 0.17f, 0, 235, 255, 170);
            box(bx + cosf(a) * 0.3f, by + sinf(a) * 0.3f, bz, 0.07f, 0.07f, 0.07f, 0, 110, 230, 40);
        }
    }
    if (!open) dz_gem(cx, g + 1.1f + sinf(gt * 1.3f) * 0.15f, cz, 0.22f, gt * 0.5f, 0); /* uyuyan yuva tasi */
    if (open) dz_gem(cx, ay, cz, 0.75f * u, gt * 3, 1);
    if (gr > 0) { /* girdap: dort kollu sarmal ve cift cerceve */
        for (int arm = 0; arm < 4; arm++)
            for (int j = 0; j < na; j++) {
                float v = j / (float)(na - 1), a = arm * (PI / 2) + v * 4.6f - gt * 2.8f, r = (0.2f + v * 2.1f) * gr, sz = (0.11f + v * 0.15f) * (far_ ? 1.5f : 1.0f);
                box(cx + cosf(a) * r, py + sinf(a) * r, cz + sinf(a * 2 + gt * 3) * 0.08f, sz, sz, 0.07f, 0, (int)(235 - 185 * v), 255 - (int)(50 * v), (int)(180 - 140 * v));
            }
        for (int k = 0; k < nr; k++) {
            float a = k * (2 * PI / nr), r = (2.45f + sinf(a * 5 + gt * 6) * 0.12f) * gr;
            box(cx + cosf(a + gt * 0.8f) * r, py + sinf(a + gt * 0.8f) * r, cz, 0.23f, 0.23f, 0.16f, 0, 70, (k & 1) ? 235 : 170, 35);
        }
        box(cx, g + 7.0f - 1.2f * (1 - gr), cz, 0.1f, 1.6f * gr, 0.1f, gt * 5, 220, 255, 150); /* tepeden besleyen isin */
    }
    bat_flush();
    sceGuEnable(GU_BLEND); sceGuDepthMask(GU_TRUE);
    if (gr > 0) { /* yumusak isik katmanlari */
        for (int k = 0; k < 3; k++) { box_alpha = 55; box(cx, py, cz, (2.2f - k * 0.55f) * gr, (1.2f + k * 0.45f) * gr, 0.02f + k * 0.01f, 0, 90, 255, 70); }
    }
    for (int i = 0; i < 14; i++) { /* yukselen toz / enerji zerreleri */
        float p = fmodf(gt * (open ? 0.5f : 0.18f) + i * 0.0714f, 1.0f), a = i * 2.39996f, r = 1.0f + (i % 5) * 0.8f;
        box_alpha = (int)(220 * sinf(p * PI));
        box(cx + cosf(a + p) * r, g + p * (open ? 6.0f : 2.0f), cz + sinf(a + p) * r, 0.07f, 0.07f, 0.07f, a, open ? 180 : 240, open ? 255 : 210, open ? 80 : 130);
    }
    for (int i = 0; i < 4 && open; i++) { box_alpha = (int)(70 * u); box(tip[i][0], tip[i][1], tip[i][2], 0.7f, 0.7f, 0.7f, gt, 150, 255, 60); }
    box_alpha = 255; bat_flush(); sceGuDepthMask(GU_FALSE); sceGuDisable(GU_BLEND);
    baton = 0;
}
/* ---- AYDINLIK DUNYA: ev sandiklari + koyluler ---- */
static void vl_update(float dt) {
    static float cd;
    if (!LIGHTW) return;
    if (vl_n < 0) { /* evleri bul: koy zemininde yatakli calisma masasi */
        int fresh = world[IDX(2, 0, 0)] != CRYOBS, y = LW_BASE + 2;
        vl_n = 0;
        for (int z = 2; z < WZ - 2; z++)
            for (int x = 8; x < WX - 8; x++) {
                if (gb(x, y, z) != WORKBENCH || vl_n >= 24) continue;
                int bed = 0;
                for (int k = 1; k <= 6; k++) if (is_bed(gb(x - k, y, z))) bed = 1;
                if (!bed) continue;
                int k = vl_n++; vl_x[k] = x; vl_z[k] = z;
                if (!fresh) continue;
                static const int O[5][2] = {{0, 1}, {0, -1}, {-1, 0}, {-1, 1}, {-1, -1}};
                for (int o = 0; o < 5; o++) {
                    int cx = x + O[o][0], cz = z + O[o][1];
                    if (gb(cx, y, cz) != AIR || !solid_b(gb(cx, y - 1, cz))) continue;
                    Chest *c = chest_new(cx, y, cz);
                    if (!c) break;
                    memset(c->s, 0, sizeof(c->s)); /* karanlik dunyadan kalan icerik olmasin */
                    sb(cx, y, cz, CHEST);
                    loot_put(c, BREAD, 1 + rnd() % 2); /* siradan ev esyalari */
                    loot_put(c, SEEDS, 1 + rnd() % 4);
                    if (rnd() & 1) loot_put(c, PLANKS, 2 + rnd() % 6); else loot_put(c, COBBLE, 3 + rnd() % 6);
                    if (!(k & 1)) loot_put(c, TMAP + (k / 2) % 6, 1); /* her iki evden birinde harita */
                    break;
                }
            }
        if (fresh && vl_n) world[IDX(2, 0, 0)] = CRYOBS;
    }
    cd -= dt;
    if (cd > 0) return;
    cd = 2.0f;
    int have = 0;
    for (int i = 0; i < MAXMOB; i++) if (mobs[i].alive && mobs[i].type == MOB_VILLAGER) have++;
    for (int k = 0; k < vl_n && have < 6; k++) {
        float ox = vl_x[k] - pl.x, oz = vl_z[k] - pl.z;
        if (ox * ox + oz * oz > 40.0f * 40.0f) continue;
        int used = 0;
        for (int i = 0; i < MAXMOB; i++) if (mobs[i].alive && mobs[i].type == MOB_VILLAGER && mobs[i].home == k) used = 1;
        if (used) continue;
        for (int t = 0; t < 30; t++) {
            int x = vl_x[k] + (int)(rnd() % 15) - 7, z = vl_z[k] + (int)(rnd() % 15) - 7;
            if (x < 2 || z < 2 || x >= WX - 2 || z >= WZ - 2) continue;
            int y = topy[x + WX * z];
            if (y < LW_BASE - 1 || y > LW_BASE + 1 || !solid_b(gb(x, y, z))) continue;
            spawn_mob(MOB_VILLAGER, x + .5f, y + 1, z + .5f);
            for (int i = 0; i < MAXMOB; i++) /* yeni dogan koyluye ev ata */
                if (mobs[i].alive && mobs[i].type == MOB_VILLAGER && mobs[i].hx == 0) { mobs[i].home = k; mobs[i].hx = x + .5f; mobs[i].hz = z + .5f; mobs[i].voice = 1e9f; have++; }
            break;
        }
    }
}
/* ================= KUM DINOZORU: col dunyasindaki dinozor iskeletinin sandigi acilinca uyanan boss =================
 * Iskeletin ortasindaki sandigi acmaya calisinca geriye firlatilirsin; kemikler kumla birlesip ayaga kalkar ve ciglik atar.
 * Saldirilari: 1) KUYRUK: sirtini donup kuyrugunu yerde savurur  2) AGIZ: yakindaki yapilara (heykel, ev catisi, kedi, kopek)
 * kosup isirir, parcayi koparir ve uzerine firlatir  3) ZIPLAMA: uzerine ziplar, inince sok dalgasi yapar.
 * Gogsunun ortasindaki BOSLUGA ok isabet ederse hasar artar (SD_WEAK). Olunca kuma doner; sandik odul verir.
 * Kemikler ve sandik savas boyunca bellekte saklanir; oyuncu olurse, boyuttan cikarsa ya da kayit alirsa geri gelir. */
#define SD_HP 260.0f
#define SD_WEAK 1.6f
enum { SD_IDLE, SD_RISE, SD_FIGHT, SD_DYING };
typedef struct {
    int state, atk, ph, hit, phase2, hold, pon, last, nrest, bx, by, bz, dir, nhid;
    u8 hid[3];
    float x, y, z, yaw, air, hp, t, at, cool, hurt, shk, jaw, walk, mv, mvT, tailA, tailLow, crouch, lunge, stepT;
    float tx, ty, tz, sx, sz, jd;
    float px, py, pz, pvx, pvy, pvz, pspin, plife;
} SDino;
static SDino sd;
typedef struct { float x, y, z, hx, hy, hz, yw, rad; u8 r, g, b, kind; } SDPart; /* kind: 0 govde, 1 gogus boslugu (zayif nokta), 2 kuyruk, 3 bas, 4 / 5 ayrinti */
#define SD_MAXP 96
static SDPart sdp[SD_MAXP]; static int sdn; static float sd_k;
static int sd_ri[640]; static u8 sd_rb[640];
static void sd_reset(void) { memset(&sd, 0, sizeof(sd)); sdn = 0; }
static void sd_bcol(u8 b, int *r, int *g, int *bl) { /* koparilan parcanin renk tonu */
    switch (b) {
    case PLANKS: *r = 170; *g = 130; *bl = 70; break;
    case OBSID: *r = 34; *g = 24; *bl = 52; break;
    case ROCK: *r = 118; *g = 118; *bl = 124; break;
    case DARKROCK: *r = 62; *g = 60; *bl = 68; break;
    case SBRICK: *r = 134; *g = 130; *bl = 120; break;
    case GOLDB: *r = 250; *g = 210; *bl = 60; break;
    case BRICK: *r = 165; *g = 72; *bl = 56; break;
    case SANDSTONE: *r = 222; *g = 198; *bl = 140; break;
    default: *r = 205; *g = 182; *bl = 126; break;
    }
}
static u8 sd_hid(int i) { return sd.nhid > 0 ? sd.hid[i % sd.nhid] : (u8)SANDSTONE; }
static float sd_turn(float cur, float tgt, float step) { /* en kisa yoldan dondur */
    float d = tgt - cur;
    while (d > PI) d -= 2 * PI;
    while (d < -PI) d += 2 * PI;
    if (d > step) d = step; else if (d < -step) d = -step;
    return cur + d;
}
static void sd_hurt_player(float dmg, float fx, float fz) { hurt(dmg); pl.vx += fx; pl.vz += fz; if (pl.vy < 6.0f) pl.vy = 6.0f; }
/* parca ekle. Yerel eksenler: f ileri (basa dogru), h yukari, s yan; yw / rad: kutu yaw ofseti ve isabet kuresi */
static void sd_add(float f, float h, float s, float hf, float hh, float hs, float ya, float rad, int r, int g, int b, int kind) {
    if (sdn >= SD_MAXP) return;
    float k = sd_k, ps = 0.72f + 0.28f * k, c = cosf(sd.yaw), sn = sinf(sd.yaw), sz = 0.55f + 0.45f * k;
    f *= ps; s *= ps;
    SDPart *p = &sdp[sdn++];
    p->x = sd.x + c * f - sn * s; p->z = sd.z + sn * f + c * s;
    p->y = sd.y + sd.air + h - (1.0f - k) * 5.5f; /* yukselirken yerin altindan cikar */
    p->hx = hf * sz; p->hy = hh * sz; p->hz = hs * sz;
    p->yw = -sd.yaw + ya; p->rad = rad * sz;
    if (kind != 5) { /* kemik rengi kumla birlesip kum rengine doner */
        float m = clampf(k * 1.5f - 0.3f, 0, 1);
        r = (int)lerp(236.0f, (float)r, m); g = (int)lerp(230.0f, (float)g, m); b = (int)lerp(208.0f, (float)b, m);
    }
    p->r = (u8)r; p->g = (u8)g; p->b = (u8)b; p->kind = (u8)kind;
}
static void sd_calc(void) { /* durumdan govde parcalarini uret: hem cizim hem isabet icin */
    sdn = 0;
    sd_k = sd.state == SD_RISE ? sm(clampf(sd.t / 5.5f, 0, 1)) : (sd.state == SD_DYING ? 1.0f - sm(clampf(sd.t / 3.0f, 0, 1)) : 1.0f);
    const int SR = 214, SG = 176, SB = 108;
    float mv = sd.mv, hip = 4.6f - sd.crouch * 1.6f + sinf(sd.walk * 2.0f) * 0.14f * mv;
    float sw = sinf(sd.walk) * mv, lift0 = fmaxf(0, cosf(sd.walk)) * 0.6f * mv, lift1 = fmaxf(0, -cosf(sd.walk)) * 0.6f * mv;
    sd_add(0, hip, 0, 3.4f, 2.0f, 2.0f, 0, 3.2f, SR, SG, SB, 0);                    /* govde */
    sd_add(-3.2f, hip - 0.2f, 0, 1.7f, 1.8f, 1.7f, 0, 2.2f, 200, 162, 96, 0);       /* kalca */
    sd_add(-0.4f, hip + 2.3f, 0, 2.7f, 0.5f, 0.9f, 0, 0, 178, 140, 84, 4);          /* sirt sirasi */
    for (int i = 0; i < 4; i++) for (int sg = -1; sg <= 1; sg += 2) sd_add(-2.2f + i * 1.3f, hip + 0.1f, sg * 2.05f, 0.14f, 1.5f, 0.1f, 0, 0, 236, 230, 208, 5); /* kaburgalar */
    sd_add(3.5f, hip + 0.75f, 0, 0.35f, 0.22f, 1.3f, 0, 0, 236, 230, 208, 5);        /* gogus boslugu: kemik cerceve */
    sd_add(3.5f, hip - 0.95f, 0, 0.35f, 0.22f, 1.3f, 0, 0, 236, 230, 208, 5);
    for (int sg = -1; sg <= 1; sg += 2) sd_add(3.5f, hip - 0.1f, sg * 1.3f, 0.35f, 0.9f, 0.22f, 0, 0, 236, 230, 208, 5);
    float pu = 0.65f + 0.35f * sinf(gt * 4.0f);
    sd_add(3.42f, hip - 0.1f, 0, 0.2f, 0.62f, 1.05f, 0, 1.05f, (int)(150 * pu + 40), (int)(40 * pu), 30, 1); /* karanlik, parlayan oyuk */
    float L = sd.lunge, fH = 6.0f + 1.7f * L, hH = hip + 3.7f - 1.0f * L, jw = sd.jaw;
    sd_add(lerp(3.6f, fH, 0.30f), lerp(hip + 1.6f, hH, 0.30f), 0, 1.15f, 1.25f, 1.25f, 0, 1.6f, SR, SG, SB, 0); /* boyun */
    sd_add(lerp(3.6f, fH, 0.68f), lerp(hip + 1.6f, hH, 0.68f), 0, 1.05f, 1.2f, 1.15f, 0, 1.5f, 205, 168, 100, 0);
    sd_add(fH, hH, 0, 1.6f, 1.2f, 1.4f, 0, 1.9f, SR, SG, SB, 3);                    /* kafa */
    sd_add(fH + 1.9f, hH + 0.1f, 0, 1.7f, 0.55f, 1.0f, 0, 1.4f, 200, 162, 96, 3);   /* ust cene */
    sd_add(fH + 1.7f, hH - 0.95f - jw * 1.2f, 0, 1.55f, 0.32f, 0.85f, 0, 1.2f, 190, 152, 90, 3); /* alt cene (agiz acilinca iner) */
    for (int i = 0; i < 4; i++) for (int sg = -1; sg <= 1; sg += 2) sd_add(fH + 1.0f + i * 0.85f, hH - 0.55f, sg * 0.8f, 0.12f, 0.28f, 0.1f, 0, 0, 240, 236, 220, 5); /* disler */
    for (int sg = -1; sg <= 1; sg += 2) sd_add(fH + 0.7f, hH + 0.65f, sg * 1.2f, 0.22f, 0.22f, 0.12f, 0, 0, 255, 90, 40, 4); /* gozler */
    if (sd.hold) { /* agizdaki koparilmis parca */
        for (int i = 0; i < 3; i++) {
            int r, g, b; sd_bcol(sd_hid(i), &r, &g, &b);
            sd_add(fH + 2.6f + i * 0.35f, hH - 0.55f - jw * 0.5f + (i == 1 ? 0.4f : 0), (i - 1) * 0.55f, 0.55f - i * 0.1f, 0.5f - i * 0.08f, 0.55f - i * 0.1f, i * 0.6f, 0, r, g, b, 4);
        }
    }
    for (int sg = -1; sg <= 1; sg += 2) { /* bacaklar */
        float swg = sw * sg, lf = sg > 0 ? lift0 : lift1, tuck = sd.air > 0.2f ? 1.0f : 0.0f;
        sd_add(-0.4f + swg * 0.6f, hip - 1.9f + tuck * 0.6f, sg * 2.0f, 1.0f, 1.8f, 0.85f, 0, 1.7f, 200, 162, 96, 0);
        sd_add(-0.2f + swg, 0.95f + lf + tuck * 1.2f, sg * 2.0f, 0.85f, 0.95f, 0.7f, 0, 1.2f, 190, 152, 90, 0);
        sd_add(0.6f + swg, 0.3f + lf + tuck * 1.2f, sg * 2.0f, 1.3f, 0.3f, 0.85f, 0, 0, 178, 140, 84, 4);
        sd_add(3.4f, hip - 0.3f, sg * 1.5f, 0.5f, 0.4f, 0.3f, 0, 0, 200, 162, 96, 4);   /* minik kollar */
        sd_add(4.1f, hip - 0.95f, sg * 1.5f, 0.4f, 0.35f, 0.25f, 0, 0, 236, 230, 208, 5);
    }
    for (int i = 0; i < 7; i++) { /* kuyruk: kalcadan yatayda doner */
        float dist = 3.9f + i * 1.3f, w = 1.55f - i * 0.18f, ang = sd.tailA * (0.3f + 0.7f * i / 6.0f);
        float th = lerp(hip - 0.2f - i * 0.15f, 1.0f + i * 0.08f, sd.tailLow);
        sd_add(-dist * cosf(ang), th, dist * sinf(ang), 0.95f, w * 0.9f, w, ang, w * 1.05f, SR - i * 3, SG - i * 3, SB - i * 2, 2);
    }
}
static float sd_ground(float x, float z) {
    int ix = (int)floorf(x), iz = (int)floorf(z);
    if (ix < 1 || iz < 1 || ix >= WX - 1 || iz >= WZ - 1) return sd.y;
    return (float)dz_h(ix, iz) + 1.0f;
}
static void sd_walk(float ang, float spd, float dt) {
    sd.x += cosf(ang) * spd * dt; sd.z += sinf(ang) * spd * dt;
    sd.walk += dt * spd * 1.25f; sd.mvT = fminf(1.6f, spd / 3.5f);
}
/* ---- kemikleri / sandigi geri koy (savas bitmeden cikilirsa) ---- */
static void sd_restore(void) {
    for (int i = 0; i < sd.nrest; i++) {
        int idx = sd_ri[i], x = idx % WX, z = (idx / WX) % WZ, y = idx / (WX * WZ);
        u8 b = sd_rb[i];
        if (cur_dim == 4) { if (is_chest(b)) chest_new(x, y, z); sb(x, y, z, b); }
        else {
            worlds[3][idx] = b;
            if (is_chest(b)) { /* baska boyuttayken col sandigi kaydi (dim 4) */
                int have = 0;
                for (int k = 0; k < MAXCHEST; k++) if (chests[k].used && chests[k].dim == 4 && chests[k].x == x && chests[k].y == y && chests[k].z == z) have = 1;
                for (int k = 0; k < MAXCHEST && !have; k++) if (!chests[k].used) {
                    memset(&chests[k], 0, sizeof(Chest)); chests[k].used = 1; chests[k].dim = 4; chests[k].x = x; chests[k].y = y; chests[k].z = z; have = 1;
                }
            }
        }
    }
}
static void sd_abort(void) { if (sd.state == SD_IDLE) return; sd_restore(); sd_reset(); }
static int sd_try_start(int x, int y, int z) { /* sandik acilmaya calisildi: iskelet sandigiysa boss baslar */
    if (cur_dim != 4 || !is_chest(gb(x, y, z)) || gb(x, y + 5, z) != WOOL) return 0;
    if (sd.state != SD_IDLE) return 1;
    sd_reset();
    sd.bx = x; sd.by = y; sd.bz = z;
    sd_ri[sd.nrest] = IDX(x, y, z); sd_rb[sd.nrest++] = gb(x, y, z);
    sb(x, y, z, AIR);
    for (int yy = y - 2; yy <= y + 9; yy++)
        for (int zz = z - 5; zz <= z + 5; zz++)
            for (int xx = x - 16; xx <= x + 14; xx++) {
                u8 b = gb(xx, yy, zz);
                int eye = b == DARKROCK && (xx == x - 11 || xx == x - 10) && zz >= z - 1 && zz <= z + 1 && yy == y + 4; /* goz cukurlari */
                if ((b == WOOL || eye) && sd.nrest < 640) { sd_ri[sd.nrest] = IDX(xx, yy, zz); sd_rb[sd.nrest++] = b; sb(xx, yy, zz, AIR); }
            }
    sd.x = x + 0.5f; sd.z = z + 0.5f; sd.y = (float)y; sd.hp = SD_HP;
    sd.yaw = atan2f(pl.z - sd.z, pl.x - sd.x);
    sd.state = SD_RISE; sd.t = 0;
    float dx = pl.x - sd.x, dz = pl.z - sd.z, d = sqrtf(dx * dx + dz * dz);
    if (d < 0.3f) { dx = 1; dz = 0; d = 1; }
    pl.vx = dx / d * 14.0f; pl.vz = dz / d * 14.0f; pl.vy = 9.0f; /* geriye firlat */
    snd(SN_RUMBLE, 1.0f, 0.6f); snd(SN_BOOM, 1.0f, 0.7f); sd.shk = 1.0f;
    sayw("KEMIKLER UYANIYOR...");
    sd_calc();
    return 1;
}
/* ---- isabet: yakin dovus ve oklar ---- */
static int sd_target(float *out) {
    if (sd.state == SD_IDLE || cur_dim != 4) return 0;
    float dx, dy, dz; look_dir(&dx, &dy, &dz);
    float ex = pl.x, ey = pl.y + eyeH, ez = pl.z;
    for (float t = 0.3f; t < 5.5f; t += 0.2f) {
        float px = ex + dx * t, py = ey + dy * t, pz = ez + dz * t;
        for (int i = 0; i < sdn; i++) {
            SDPart *p = &sdp[i];
            if (p->rad <= 0) continue;
            float ax = px - p->x, ay = py - p->y, az = pz - p->z;
            if (ax * ax + ay * ay + az * az < p->rad * p->rad) { *out = t; return 1; }
        }
    }
    return 0;
}
static void sd_hit(float dmg) {
    if (sd.state != SD_FIGHT) return;
    sd.hp -= dmg; sd.hurt = 0.18f;
    snd_at(SN_HIT, sd.x, sd.y + 4.0f, sd.z, 1.0f, 0.7f);
    if (sd.hp <= 0) {
        sd.hp = 0; sd.state = SD_DYING; sd.t = 0; sd.atk = 0; sd.pon = 0; sd.hold = 0; sd.shk = 1.0f;
        snd(SN_ROAR, 1.0f, 1.3f); snd(SN_RUMBLE, 1.0f, 0.6f);
        return;
    }
    if (!sd.phase2 && sd.hp <= SD_HP * 0.5f) { /* ofkelenir: daha hizli ve sik saldirir */
        sd.phase2 = 1; sd.atk = 0; sd.hold = 0; sd.pon = 0; sd.cool = 1.2f; sd.shk = 1.0f;
        snd(SN_ROAR, 1.0f, 1.7f);
    }
}
static void sd_arrow(Arrow *a) {
    if (sd.state == SD_IDLE || sd.state == SD_DYING || cur_dim != 4) return;
    int in = 0, weak = 0;
    for (int i = 0; i < sdn; i++) {
        SDPart *p = &sdp[i];
        if (p->rad <= 0) continue;
        float dx = a->x - p->x, dy = a->y - p->y, dz = a->z - p->z;
        if (dx * dx + dy * dy + dz * dz < p->rad * p->rad) { in = 1; if (p->kind == 1) weak = 1; }
    }
    if (!in) return;
    a->on = 0;
    if (sd.state != SD_FIGHT) return;
    sd_hit(a->dmg * (weak ? SD_WEAK : 1.0f));
    if (weak) snd_at(SN_HIT, a->x, a->y, a->z, 1.0f, 1.7f); /* zayif nokta: ekstra tik sesi */
}
static void sd_push(void) { /* govdeye girilemez */
    if (pl.y + 1.8f <= sd.y + sd.air || pl.y >= sd.y + sd.air + 6.5f) return;
    static const float F[2] = {-1.6f, 1.8f};
    float c = cosf(sd.yaw), s = sinf(sd.yaw);
    for (int i = 0; i < 2; i++) {
        float cx = sd.x + c * F[i], cz = sd.z + s * F[i], dx = pl.x - cx, dz = pl.z - cz, d = sqrtf(dx * dx + dz * dz), r = 2.95f;
        if (d >= r) continue;
        if (d < 0.01f) { dx = 1; dz = 0; d = 1; }
        pl.x = cx + dx / d * r; pl.z = cz + dz / d * r; pl.vx *= 0.5f; pl.vz *= 0.5f;
    }
}
/* ---- agiz saldirisi: yakindaki bir yapi bulunur, kosulur, isirilip koparilir, firlatilir ---- */
static int sd_pick_target(void) { /* zeminin ustunde duran, kum / kaktus olmayan yapi blogu: heykel, ev catisi, kedi, kopek... */
    float best = 1e9f; int found = 0;
    for (int k = 0; k < 90; k++) {
        float a = rndf() * 2 * PI, r = 7.0f + rndf() * 36.0f;
        int x = (int)(sd.x + cosf(a) * r), z = (int)(sd.z + sinf(a) * r);
        if (x < 3 || z < 3 || x >= WX - 3 || z >= WZ - 3) continue;
        int g = dz_h(x, z);
        for (int y = g + 16; y > g; y--) {
            u8 b = gb(x, y, z);
            if (b == AIR || b == SAND || b == CACTUS) continue;
            if (b != WOOL && !is_chest(b) && r < best) { best = r; sd.tx = x + 0.5f; sd.ty = y + 0.5f; sd.tz = z + 0.5f; found = 1; }
            break;
        }
    }
    return found;
}
static int sd_rip(void) { /* hedefin cevresindeki yapi bloklarini kopar; kac blok koptu */
    int cx = (int)floorf(sd.tx), cy = (int)floorf(sd.ty), cz = (int)floorf(sd.tz), n = 0;
    sd.nhid = 0;
    for (int dz = -3; dz <= 3 && n < 140; dz++)
        for (int dy = -3; dy <= 3 && n < 140; dy++)
            for (int dx = -3; dx <= 3 && n < 140; dx++) {
                if (dx * dx + dy * dy + dz * dz > 11) continue;
                int x = cx + dx, y = cy + dy, z = cz + dz;
                if (!inb(x, y, z) || x < 2 || z < 2 || x >= WX - 2 || z >= WZ - 2) continue;
                u8 b = gb(x, y, z);
                if (b == AIR || b == SAND || b == CACTUS || b == WOOL || is_chest(b) || unbreakable(b) || y <= dz_h(x, z)) continue;
                if (sd.nhid < 3) { int seen = 0; for (int j = 0; j < sd.nhid; j++) if (sd.hid[j] == b) seen = 1; if (!seen) sd.hid[sd.nhid++] = b; }
                sb(x, y, z, AIR); n++;
                if (n % 6 == 1) spawn_particles(x, y, z, b);
            }
    return n;
}
static void sd_throw(void) { /* basi kaldirilmis agizdan oyuncuya dogru yay */
    float c = cosf(sd.yaw), s = sinf(sd.yaw);
    float ox = sd.x + c * 8.0f, oz = sd.z + s * 8.0f, oy = sd.y + 9.2f;
    float dist = sqrtf((pl.x - ox) * (pl.x - ox) + (pl.z - oz) * (pl.z - oz)), T = clampf(dist / 20.0f, 0.55f, 1.5f);
    float tx = pl.x + pl.vx * T * 0.5f, tz = pl.z + pl.vz * T * 0.5f;
    sd.px = ox; sd.py = oy; sd.pz = oz;
    sd.pvx = (tx - ox) / T; sd.pvz = (tz - oz) / T;
    sd.pvy = ((pl.y + 0.9f) - oy + 0.5f * 16.0f * T * T) / T;
    sd.pon = 1; sd.pspin = 0; sd.plife = 5.0f;
    snd_at(SN_CLOTH, ox, oy, oz, 1.0f, 0.5f); snd_at(SN_ROAR, ox, oy, oz, 0.6f, 1.4f);
}
static void sd_proj_update(float dt) {
    sd.plife -= dt; sd.pspin += dt * 6.0f;
    sd.pvy -= 16.0f * dt;
    sd.px += sd.pvx * dt; sd.py += sd.pvy * dt; sd.pz += sd.pvz * dt;
    int hitp = 0;
    float dx = pl.x - sd.px, dy = pl.y + 0.9f - sd.py, dz = pl.z - sd.pz;
    if (dx * dx + dy * dy + dz * dz < 1.7f * 1.7f) {
        float d = sqrtf(sd.pvx * sd.pvx + sd.pvz * sd.pvz) + 0.001f;
        sd_hurt_player(6.0f, sd.pvx / d * 9.0f, sd.pvz / d * 9.0f); hitp |= 1;
    }
    int bx = (int)floorf(sd.px), by = (int)floorf(sd.py), bz = (int)floorf(sd.pz);
    if (solid_b(gb(bx, by, bz)) || sd.plife <= 0) hitp |= 2;
    if (!hitp) return;
    for (int k = 0; k < 9; k++) spawn_particles(bx + (int)(rnd() % 3) - 1, by, bz + (int)(rnd() % 3) - 1, sd_hid(k));
    snd_at(SN_BOOM, sd.px, sd.py, sd.pz, 1.0f, 0.9f); sd.shk = fmaxf(sd.shk, 0.35f);
    if (!(hitp & 1)) { /* yere carpti: sicrama hasari */
        float ex = pl.x - sd.px, ez = pl.z - sd.pz, ed = sqrtf(ex * ex + ez * ez) + 0.001f;
        if (ed < 2.8f && fabsf(pl.y - sd.py) < 2.5f) sd_hurt_player(3.5f, ex / ed * 7.0f, ez / ed * 7.0f);
    }
    sd.pon = 0;
}
static void sd_land(void) { /* ziplama sonrasi sok dalgasi */
    sd.shk = 1.0f; sd.air = 0;
    snd_at(SN_BOOM, sd.x, sd.y, sd.z, 1.0f, 0.6f); snd_at(SN_RUMBLE, sd.x, sd.y, sd.z, 1.0f, 0.5f);
    for (int k = 0; k < 16; k++) {
        float a = k * (2 * PI / 16) + rndf() * 0.3f, r = 2.5f + rndf() * 4.0f;
        spawn_particles((int)floorf(sd.x + cosf(a) * r), (int)floorf(sd.y), (int)floorf(sd.z + sinf(a) * r), SAND);
    }
    float dx = pl.x - sd.x, dz = pl.z - sd.z, d = sqrtf(dx * dx + dz * dz) + 0.001f;
    if (pl.y < sd.y + 0.9f) { /* tam inerken havada olan kurtulur */
        if (d < 3.4f) sd_hurt_player(9.0f, dx / d * 12.0f, dz / d * 12.0f);
        else if (d < 7.0f) sd_hurt_player(6.0f, dx / d * 10.0f, dz / d * 10.0f);
    }
}
static void sd_reward(void) { /* kuma dondu: iskeletin yerinde odul sandigi kalir */
    int x = sd.bx, y = sd.by, z = sd.bz;
    Chest *c = chest_new(x, y, z);
    if (c) {
        memset(c->s, 0, sizeof(c->s));
        loot_put(c, DSTONE, 2 + (int)(rnd() % 2)); /* dinozor tas agi: 2 tanesi + cubuk = kemik kilici */
        loot_put(c, DIAMOND, 3 + (int)(rnd() % 3)); loot_put(c, INGOT_G, 5 + (int)(rnd() % 4)); loot_put(c, OBSID, 4 + (int)(rnd() % 3));
        loot_roll(c, LOOT_R, NL(LOOT_R), 2); loot_roll(c, LOOT_M, NL(LOOT_M), 2);
        sb(x, y, z, CHEST + 2);
    }
    sd_reset();
    sayw("KUM DINOZORU KUMA DONUSTU");
}
static void sd_pick(float pd, float pdx, float pdz) { /* siradaki saldiri */
    float r = rndf();
    int a;
    (void)pdx; (void)pdz;
    if (pd < 10.0f) a = r < 0.5f ? 1 : (r < 0.7f ? 3 : 2);
    else a = r < 0.45f ? 3 : 2;
    if (a == sd.last && rndf() < 0.6f) a = a == 3 ? 2 : 3;
    if (a == 2 && !sd_pick_target()) a = 3;
    sd.last = sd.atk = a; sd.at = 0; sd.ph = 0; sd.hit = 0; sd.dir = (rnd() & 1) ? 1 : -1;
}
static void sd_update(float dt) {
    if (sd.hurt > 0) sd.hurt -= dt;
    sd.shk = fmaxf(0, sd.shk - dt * 1.3f);
    if (sd.state == SD_IDLE) return;
    if (cur_dim != 4 || state == ST_DEAD) { sd_abort(); return; }
    sd.t += dt; sd.mvT = 0;
    float pdx = pl.x - sd.x, pdz = pl.z - sd.z, pd = sqrtf(pdx * pdx + pdz * pdz) + 0.001f, pa = atan2f(pdz, pdx);
    float tCr = 0, tLu = 0, tJa = 0.12f, tTa = sinf(gt * 1.6f) * 0.3f, tLo = 0; int direct = 0;
    if (sd.state == SD_RISE) {
        sd.yaw = sd_turn(sd.yaw, pa, 1.2f * dt);
        sd.shk = fmaxf(sd.shk, 0.7f);
        sd.stepT -= dt;
        if (sd.stepT <= 0) { /* toprak fiskirir */
            sd.stepT = 0.12f;
            for (int k = 0; k < 2; k++) spawn_particles((int)floorf(sd.x + (rndf() - 0.5f) * 14.0f), (int)floorf(sd.y), (int)floorf(sd.z + (rndf() - 0.5f) * 9.0f), SAND);
        }
        tJa = 0.0f; tCr = 0.3f * (1.0f - sm(clampf(sd.t / 5.5f, 0, 1)));
        if (!sd.hit && sd.t >= 4.8f) { sd.hit = 1; snd(SN_ROAR, 1.0f, 1.65f); snd(SN_ROAR, 0.7f, 1.15f); sd.shk = 1.0f; tJa = 1.0f; } /* dinozor cigligi */
        if (sd.t >= 4.8f) tJa = 1.0f;
        if (sd.t >= 6.6f) { sd.state = SD_FIGHT; sd.t = 0; sd.cool = 0.9f; sd.hit = 0; }
    } else if (sd.state == SD_FIGHT) {
        if (sd.cool > 0) sd.cool -= dt;
        float rage = sd.phase2 ? 1.25f : 1.0f;
        if (sd.atk == 0) {
            sd.yaw = sd_turn(sd.yaw, pa, 2.6f * dt);
            if (pd > 9.0f) sd_walk(pa, 4.2f * rage, dt);
            if (sd.cool <= 0 && pd < 60.0f) sd_pick(pd, pdx, pdz);
        } else if (sd.atk == 1) { /* KUYRUK: sirtini doner, kuyrugu yerde savurur */
            sd.at += dt; tLo = 1.0f;
            if (sd.ph == 0) {
                sd.yaw = sd_turn(sd.yaw, pa + PI, 5.0f * dt);
                tTa = -1.5f * sd.dir;
                if (sd.at >= 0.95f) { sd.ph = 1; sd.at = 0; snd_at(SN_CLOTH, sd.x, sd.y + 2.0f, sd.z, 1.0f, 0.45f); }
            } else if (sd.ph == 1) {
                sd.tailA = lerp(-1.5f * sd.dir, 1.5f * sd.dir, sm(clampf(sd.at / 0.45f, 0, 1))); direct = 1;
                if (!sd.hit)
                    for (int i = 0; i < sdn; i++) {
                        SDPart *p = &sdp[i];
                        if (p->kind != 2) continue;
                        float dx = pl.x - p->x, dz = pl.z - p->z, rr = p->rad + 0.6f;
                        if (dx * dx + dz * dz < rr * rr && pl.y < p->y + p->hy + 0.4f && pl.y + 1.8f > p->y - p->hy) {
                            float hx = pl.x - sd.x, hz = pl.z - sd.z, hd = sqrtf(hx * hx + hz * hz) + 0.001f;
                            sd_hurt_player(5.0f, hx / hd * 11.0f, hz / hd * 11.0f); sd.hit = 1;
                            snd_at(SN_HIT, pl.x, pl.y, pl.z, 1.0f, 0.55f);
                            break;
                        }
                    }
                if (sd.at >= 0.62f) { sd.ph = 2; sd.at = 0; }
            } else {
                tTa = 0; tLo = sd.at < 0.3f ? 1.0f : 0;
                if (sd.at >= 0.8f) { sd.atk = 0; sd.cool = sd.phase2 ? 0.8f : 1.5f; }
            }
        } else if (sd.atk == 2) { /* AGIZ: yapiyi isirip kopar, sonra firlat */
            sd.at += dt;
            float ta = atan2f(sd.tz - sd.z, sd.tx - sd.x), td = sqrtf((sd.tx - sd.x) * (sd.tx - sd.x) + (sd.tz - sd.z) * (sd.tz - sd.z));
            if (sd.ph == 0) {
                sd.yaw = sd_turn(sd.yaw, ta, 6.0f * dt);
                tJa = 0.5f; tLu = 0.3f;
                if (td > 9.8f) sd_walk(sd.yaw, 10.0f * rage, dt);
                if (td <= 9.8f || sd.at > 5.0f) { sd.ph = 1; sd.at = 0; }
            } else if (sd.ph == 1) {
                sd.yaw = sd_turn(sd.yaw, ta, 6.0f * dt);
                if (sd.at < 0.4f) { tJa = 1.0f; tLu = sd.at / 0.4f; } else { tJa = 0.0f; tLu = 1.0f; }
                if (!sd.hit && sd.at >= 0.46f) {
                    sd.hit = 1;
                    if (sd_rip() > 0) { sd.hold = 1; snd_at(SN_BOOM, sd.tx, sd.ty, sd.tz, 1.0f, 1.3f); sd.shk = fmaxf(sd.shk, 0.4f); }
                }
                if (sd.at >= 0.85f) { if (sd.hold) { sd.ph = 2; sd.at = 0; } else { sd.atk = 0; sd.cool = 0.6f; } }
            } else if (sd.ph == 2) { /* basini kaldirir, oyuncuya doner */
                sd.yaw = sd_turn(sd.yaw, pa, 6.0f * dt);
                tLu = -1.0f; tJa = 0.15f;
                if (sd.at >= 0.75f) { sd_throw(); sd.hold = 0; sd.ph = 3; sd.at = 0; }
            } else {
                tLu = 0.4f; tJa = 0.9f;
                if (sd.at >= 0.9f) { sd.atk = 0; sd.cool = sd.phase2 ? 0.7f : 1.4f; }
            }
        } else { /* ZIPLAMA */
            sd.at += dt;
            if (sd.ph == 0) {
                sd.yaw = sd_turn(sd.yaw, pa, 5.0f * dt);
                tCr = sm(clampf(sd.at / 0.8f, 0, 1)); tJa = 0.4f; tLu = 0.4f * tCr;
                if (sd.at >= 0.85f) {
                    sd.ph = 1; sd.at = 0; sd.sx = sd.x; sd.sz = sd.z;
                    sd.tx = pl.x + pl.vx * 0.25f; sd.tz = pl.z + pl.vz * 0.25f;
                    float dx = sd.tx - sd.x, dz = sd.tz - sd.z;
                    sd.jd = clampf(sqrtf(dx * dx + dz * dz) / 17.0f, 0.75f, 1.35f);
                    snd_at(SN_ROAR, sd.x, sd.y + 5.0f, sd.z, 0.8f, 1.5f);
                }
            } else if (sd.ph == 1) {
                float u = clampf(sd.at / sd.jd, 0, 1), dx = sd.tx - sd.sx, dz = sd.tz - sd.sz, dd = sqrtf(dx * dx + dz * dz);
                sd.x = lerp(sd.sx, sd.tx, u); sd.z = lerp(sd.sz, sd.tz, u);
                sd.air = sinf(u * PI) * (4.0f + dd * 0.14f);
                if (dd > 0.5f) sd.yaw = sd_turn(sd.yaw, atan2f(dz, dx), 8.0f * dt);
                tLu = 0.6f; tJa = 0.8f; sd.crouch = 0;
                if (u >= 1.0f) { sd_land(); sd.ph = 2; sd.at = 0; }
            } else {
                tCr = 0.5f * (1.0f - sm(clampf(sd.at / 0.9f, 0, 1))); tJa = 0.2f;
                if (sd.at >= 1.0f) { sd.atk = 0; sd.cool = sd.phase2 ? 0.5f : 1.3f; }
            }
        }
        if (sd.atk != 3) sd.air = 0;
        if (sd.pon) sd_proj_update(dt);
    } else { /* SD_DYING: kuma coker */
        sd.shk = fmaxf(sd.shk, 0.5f); sd.air = 0;
        sd.stepT -= dt;
        if (sd.stepT <= 0) { sd.stepT = 0.08f; for (int k = 0; k < 2; k++) spawn_particles((int)floorf(sd.x + (rndf() - 0.5f) * 12.0f), (int)floorf(sd.y), (int)floorf(sd.z + (rndf() - 0.5f) * 8.0f), SAND); }
        tCr = 1.0f; tTa = 0; tJa = 0.6f;
        if (sd.t >= 3.2f) { sd_reward(); return; }
    }
    /* durusu hedeflere yumusat */
    float k1 = fminf(1.0f, dt * 7.0f);
    sd.crouch += (tCr - sd.crouch) * k1; sd.lunge += (tLu - sd.lunge) * fminf(1.0f, dt * 9.0f);
    sd.jaw += (tJa - sd.jaw) * fminf(1.0f, dt * 12.0f); sd.tailLow += (tLo - sd.tailLow) * fminf(1.0f, dt * 8.0f);
    if (!direct) sd.tailA += (tTa - sd.tailA) * fminf(1.0f, dt * 6.0f);
    sd.mv += (sd.mvT - sd.mv) * fminf(1.0f, dt * 8.0f);
    if (sd.atk != 3 || sd.ph != 1) { float g = sd_ground(sd.x, sd.z); sd.y += (g - sd.y) * fminf(1.0f, dt * 10.0f); }
    if (sd.state == SD_FIGHT && sd.mv > 0.5f) { /* adim sesi + hafif titreme */
        sd.stepT -= dt * sd.mv;
        if (sd.stepT <= 0) { sd.stepT = 0.38f; snd_at(SN_RUMBLE, sd.x, sd.y, sd.z, 0.5f, 1.2f); sd.shk = fmaxf(sd.shk, 0.12f); }
    }
    if (sd.state != SD_DYING) sd_push();
    sd_calc();
}
static void draw_sd(void) {
    if (sd.state == SD_IDLE || cur_dim != 4) return;
    if (!in_view(sd.x, sd.y + 5.0f + sd.air, sd.z, 26.0f)) return;
    int fl = sd.hurt > 0 ? 55 : 0;
    baton = 1;
    for (int i = 0; i < sdn; i++) {
        SDPart *p = &sdp[i];
        int r = p->r + fl, g = p->g + fl, b = p->b + fl;
        box(p->x, p->y, p->z, p->hx, p->hy, p->hz, p->yw, r > 255 ? 255 : r, g > 255 ? 255 : g, b > 255 ? 255 : b);
    }
    if (sd.pon)
        for (int i = 0; i < 4; i++) { /* firlatilan, donen parca */
            int r, g, b; sd_bcol(sd_hid(i), &r, &g, &b);
            float a = sd.pspin + i * 1.57f;
            box(sd.px + cosf(a) * 0.5f, sd.py + ((i & 1) ? 0.35f : -0.3f), sd.pz + sinf(a) * 0.5f, 0.55f - i * 0.06f, 0.5f, 0.55f - i * 0.06f, a, r, g, b);
        }
    bat_flush(); baton = 0;
}
static void draw_sd_hud(void) {
    if (cur_dim != 4 || sd.state != SD_FIGHT) return;
    float f = clampf(sd.hp / SD_HP, 0, 1);
    int w = 220, x = (SCR_W - w) / 2, y = 16;
    ctext(SCR_W / 2, 4, 1, 0xFFFFFFFF, "KUM DINOZORU");
    rect(x - 2, y - 2, w + 4, 10, RGBA(0, 0, 0, 200));
    rect(x, y, w, 6, RGBA(48, 40, 26, 255));
    rect(x, y, (int)(w * f), 6, sd.phase2 ? RGBA(232, 92, 52, 255) : RGBA(224, 182, 102, 255));
    rect(x + w / 2, y - 2, 1, 10, RGBA(255, 255, 255, 120));
}

/* ================= YETI: buz magarasinin altindaki arenanin bossu =================
 * Magara salonuna girince zemin coker, oyuncu yavasca suzulup altindaki buyuk magaraya (arena) iner. Arenanin kuzeyindeki karanli odanin
 * duvari patlar, Yeti cikar, seni gorunce sinirlenip maymun gibi gogsune vurur ve sopasiyla saldirir:
 *   1) SOPA: kosup sopayi ard arda savurur   2) YERE VURUS: tavandaki sarkitlari ustune dusurur
 *   3) TELEFON: konusup yukaridan kardan adamlar atar; kardan adamlar yavas kar topu firlatir
 *   4) BUMERANG: sopayi firlatip yakalar (faza gore 2 / 4 kez), son yakalamada eli havada birkac sn bekler (o sirada daha cok hasar yer)
 * Faz 2 (can yarisinda): daha cok sopa / bumerang / kardan adam / sarkit, daha hizli. Yenilince odul sandigi + cikis merdiveni olusur.
 * Arena koordinatlari dag bolgesi dizisinin y = 0 satirina isaretlenir (kayitla gelir). */
#define YT_R 22
#define YT_FLOORY 8
#define YT_HP 300.0f
enum { YT_SLEEP, YT_EMERGE, YT_RAGE, YT_FIGHT, YT_DYING, YT_FRIEND, YT_ASK };
typedef struct {
    int state, atk, ph, hit, phase2, club, nthrow, nmax, nswing, last, scanned, ok, ax, az, hy, col, coll, aim, nrest, cst, pass;
    float x, y, z, yaw, hp, t, at, cool, hurt, shk, walk, mv, mvT, lean, beatT, jaw, phone, hold, wait, collT, glideT, sw, tailt;
    float cx, cy, cz, sx, sz, tx, tz, cT, cspin, cdur;
    int runs, askph, smash; /* cal-kac sayisi, sorgu asamasi, firlatirken kir */
    float askT, burnT, hotT, wx, wy, wz; /* wx..: vurulan nokta */
    float grabT, knockT, snore; /* yakalama, kapi calma, horlama */
    int angry; /* kardan adamlari yok edildi: hucum edip sopayla vuracak */
    int fph, pose, hmeat, sit, seat, gifted, graw, gcooked, gfood, gshiny, wp, served, ghair; /* DOST YETI: ziyaret evresi, poz, eldeki et, oturma, hediyeler */
    float fT, giftT, gy, yoff, cookT, sx0, sy0, sz0;
    float rise, noise, pokeT; /* yataktan dogrulma, gurultu birikimi, iki uyari arasi sure */
} Yeti;
/* dost yeti evreleri (kapi calininca yavas yavas): uyan - kapiya yuru - ac - el salla - bekle - (uzaklasinca) kapat - yatagina yuru - yat */
enum { FP_IDLE, FP_WAKE, FP_TODOOR, FP_OPEN, FP_WAVE, FP_ASIDE, FP_TOCLOSE, FP_CLOSE, FP_TOBED, FP_LIE,
       FP_RECV, FP_SHRUG, FP_HAPPY, FP_EATNOW, FP_TOPLAYER, FP_GRAB, FP_CARRY, FP_SETDOWN, FP_TOSTOVE, FP_COOK,
       FP_SERVE, FP_TOCHAIR, FP_SITEAT, FP_STAND, FP_FEAR, FP_CURIOUS, FP_KEY, FP_BACK, FP_TOWALL, FP_SMASH,
       FP_WARN, FP_CHASE, FP_SNATCH, FP_TOSS, FP_SLAM };
enum { PO_NONE, PO_STARTLE, PO_WAVE, PO_REACH, PO_REACH2, PO_SHRUG, PO_STRETCH, PO_OFFER, PO_EAT, PO_STIR };
static Yeti yt;
typedef struct { int scanned, st, armed, bz; float t; } YDun; /* ZINDAN KAPISI: st 0 kapali, 1 aciliyor, 2 acik, 3 kapaniyor (kilitleniyor) */
static YDun yd;
typedef struct { int on, landed; float x, y, z, vy, hp, t, thr, yaw; } YSnow;
typedef struct { int on; float x, y, z, vx, vy, vz, life; } YBall;
typedef struct { int on, hit; float x, y, z, vy, delay; } YIce;
#define YT_NSN 6
#define YT_NBL 12
#define YT_NIC 14
static YSnow ysn[YT_NSN]; static YBall ybl[YT_NBL]; static YIce yic[YT_NIC];
#define YT_MAXP 160
static SDPart ytp[YT_MAXP]; static int ytn;
static int yt_ri[48]; static u8 yt_rb[48];
static void yt_reset(void) { memset(&yt, 0, sizeof(yt)); memset(&yd, 0, sizeof(yd)); memset(ysn, 0, sizeof(ysn)); memset(ybl, 0, sizeof(ybl)); memset(yic, 0, sizeof(yic)); ytn = 0; }
static void yt_scan(void) { /* arena koordinatlari dag bolgesi dizisinin y = 0 satirindan okunur */
    u8 *W = worlds[4];
    yt.scanned = 1; yt.ok = W[IDX(1, 0, 0)] == GLOW;
    if (!yt.ok) return;
    yt.ax = W[IDX(2, 0, 0)] * 16 + W[IDX(3, 0, 0)]; yt.az = W[IDX(4, 0, 0)] * 16 + W[IDX(5, 0, 0)];
    yt.col = W[IDX(6, 0, 0)] == GLOW; yt.hy = W[IDX(7, 0, 0)] * 16 + W[IDX(8, 0, 0)];
}
static float yt_ceil(float d) { /* arena tavan yuksekligi (merkezden d uzakta) */
    float q = d / YT_R, cc = yt.hy - 7 < 24 ? (float)(yt.hy - 7) : 24.0f;
    if (cc < 18) cc = 18;
    return cc - q * q * 8.0f;
}
static int yt_los(float ex, float ey, float ez, float tx, float ty, float tz) {
    float dx = tx - ex, dy = ty - ey, dz = tz - ez, d = sqrtf(dx * dx + dy * dy + dz * dz);
    int n = (int)(d / 0.6f) + 1;
    for (int i = 1; i < n; i++) { float f = (float)i / n; if (solid_b(gb((int)floorf(ex + dx * f), (int)floorf(ey + dy * f), (int)floorf(ez + dz * f)))) return 0; }
    return 1;
}
/* ---- parcalar (govde, kollar, sopa): yerel eksenler f ileri, h yukari, s yan ---- */
static void yt_add(float f, float h, float s, float hf, float hh, float hs, float ya, float rad, int r, int g, int b, int kind) {
    if (ytn >= YT_MAXP) return;
    float c = cosf(yt.yaw), sn = sinf(yt.yaw);
    SDPart *p = &ytp[ytn++];
    p->x = yt.x + c * f - sn * s; p->z = yt.z + sn * f + c * s; p->y = yt.y + h;
    p->hx = hf; p->hy = hh; p->hz = hs; p->yw = -yt.yaw + ya; p->rad = rad;
    p->r = (u8)r; p->g = (u8)g; p->b = (u8)b; p->kind = (u8)kind;
}
static void yt_limb(float sf, float sh, float ss, float hf, float hh, float hs, float t, int r, int g, int b) { /* omuz -> dirsek -> el: kucuk kupler zinciri */
    float ef = (sf + hf) * 0.5f + 0.15f, eh = (sh + hh) * 0.5f - 0.55f, es = (sf == hf && ss == hs) ? ss : (ss + hs) * 0.5f + (ss > 0 ? 0.55f : -0.55f);
    for (int i = 0; i <= 4; i++) { float u = i / 4.0f; yt_add(lerp(sf, ef, u), lerp(sh, eh, u), lerp(ss, es, u), t, t, t, 0, 0, r, g, b, 4); }
    for (int i = 1; i <= 4; i++) { float u = i / 4.0f; yt_add(lerp(ef, hf, u), lerp(eh, hh, u), lerp(es, hs, u), t * (1.0f + u * 0.2f), t * (1.0f + u * 0.2f), t * (1.0f + u * 0.2f), 0, 0, r, g, b, 4); }
    yt_add(lerp(ef, hf, 0.75f), lerp(eh, hh, 0.75f), lerp(es, hs, 0.75f), t * 1.45f, t * 0.8f, t * 1.45f, 0, 0, 246, 249, 253, 4); /* bilek tuyu */
    yt_add(hf, hh, hs, t * 1.6f, t * 1.5f, t * 1.6f, 0, 0, 150, 166, 190, 4); /* yumruk */
    for (int k = -1; k <= 1; k++) yt_add(hf + t * 1.65f, hh - t * 0.4f, hs + k * t, t * 0.35f, t * 0.45f, t * 0.32f, 0, 0, 74, 84, 104, 4); /* parmaklar */
}
static void yt_clubdraw(float hf, float hh, float hs, float phi) { /* elden cikan sopa: phi = yukari 90, one 0, one-asagi negatif */
    for (int k = 4; k <= 6; k += 2) for (int sg = -1; sg <= 1; sg += 2) /* sopanin ucunda buz dikenleri */
        yt_add(hf + cosf(phi) * k * 0.55f, hh + sinf(phi) * k * 0.55f, hs + sg * 0.62f, 0.13f, 0.13f, 0.2f, 0, 0, 150, 220, 250, 4);
    yt_add(hf + cosf(phi) * 0.3f, hh + sinf(phi) * 0.3f, hs, 0.31f, 0.31f, 0.31f, 0, 0, 62, 44, 34, 4); /* deri sargi */
    for (int i = 0; i <= 6; i++) {
        float u = i * 0.55f, th = 0.26f + (i > 3 ? (i - 3) * 0.09f : 0);
        yt_add(hf + cosf(phi) * u, hh + sinf(phi) * u, hs, th, th, th, 0, 0, i > 4 ? 150 : 120, i > 4 ? 120 : 84, i > 4 ? 80 : 52, 4);
    }
}
static void yt_detail(float body, float lean, float hf, float hh) { /* boynuz, burun, kas yapisi, tuy tutamlari */
    for (int sg = -1; sg <= 1; sg += 2) {
        yt_add(hf, hh + 0.8f, sg * 0.8f, 0.26f, 0.22f, 0.24f, 0, 0, 120, 112, 104, 4);             /* boynuz: uc parca, yukari kivrik */
        yt_add(hf - 0.1f, hh + 1.05f, sg * 1.12f, 0.19f, 0.22f, 0.19f, 0, 0, 160, 150, 136, 4);
        yt_add(hf - 0.15f, hh + 1.45f, sg * 1.22f, 0.11f, 0.25f, 0.11f, 0, 0, 214, 204, 186, 4);
        yt_add(hf, hh + 0.05f, sg * 0.88f, 0.3f, 0.3f, 0.14f, 0, 0, 222, 230, 240, 4);             /* yanak tuyu */
        yt_add(lean * 0.6f + 1.5f, body + 0.65f, sg * 0.55f, 0.14f, 0.45f, 0.46f, 0, 0, 148, 164, 188, 4); /* gogus kasi */
        yt_add(lean * 0.9f + 0.2f, body + 2.0f, sg * 1.75f, 0.75f, 0.35f, 0.55f, 0, 0, 244, 247, 252, 4);  /* omuz tuyu */
        yt_add(lean * 0.9f - 0.2f, body + 2.35f, sg * 1.45f, 0.35f, 0.25f, 0.3f, 0, 0, 208, 218, 232, 4);
        yt_add(lean * 0.3f, 2.4f, sg * 0.95f, 0.78f, 0.35f, 0.72f, 0, 0, 236, 241, 248, 4);        /* kalca tuyu */
        for (int k = -1; k <= 1; k++) yt_add(1.4f, 0.14f, sg * 0.85f + k * 0.42f, 0.16f, 0.12f, 0.11f, 0, 0, 70, 78, 96, 4); /* ayak pencesi */
    }
    yt_add(hf + 1.0f, hh - 0.08f, 0, 0.16f, 0.17f, 0.22f, 0, 0, 74, 88, 118, 4);                   /* burun */
    for (int k = 0; k < 4; k++) yt_add(lean * (0.7f - k * 0.1f) - 1.35f, body + 1.0f - k * 0.65f, 0, 0.25f, 0.28f, 0.75f - k * 0.12f, 0, 0, 200 + (k & 1) * 30, 212 + (k & 1) * 26, 230, 4); /* sirt yelesi */
    for (int k = -1; k <= 1; k++) yt_add(lean * 0.6f + 1.45f, body - 0.55f - (k == 0) * 0.2f, k * 0.5f, 0.12f, 0.3f, 0.2f, 0, 0, 238, 242, 248, 4); /* karin tutamlari */
}
static void yt_calc(void) {
    ytn = 0;
    float mv = yt.mv, lean = yt.lean + 0.5f * mv, bob = sinf(yt.walk * 2.0f) * 0.18f * mv;
    float body = 3.5f + bob - yt.sit * 0.8f - (yt.state == YT_DYING ? sm(clampf(yt.t / 2.5f, 0, 1)) * 1.8f : 0);
    const int FR = 236, FG = 240, FB = 246; /* yeti tuyu */
    yt_add(lean * 0.6f, body, 0, 1.5f, 1.8f, 1.35f, 0, 2.7f, FR, FG, FB, 0);                    /* govde */
    yt_add(lean * 0.9f + 0.3f, body + 1.5f, 0, 1.3f, 0.65f, 2.0f, 0, 2.3f, 224, 230, 238, 0);   /* omuzlar */
    yt_add(lean * 0.6f - 1.0f, body + 1.5f, 0, 0.9f, 0.7f, 1.5f, 0, 0, 214, 222, 232, 4);       /* sirt tuyu */
    yt_add(lean * 0.6f + 1.45f, body - 0.2f, 0, 0.12f, 1.1f, 0.9f, 0, 0, 200, 214, 230, 4);     /* gogus (acik) */
    float hf = 0.9f + lean * 1.1f, hh = body + 2.7f - (yt.state == YT_DYING ? sm(clampf(yt.t / 2.5f, 0, 1)) * 0.8f : 0);
    yt_add(hf, hh, 0, 0.9f, 0.85f, 0.85f, 0, 1.4f, FR, FG, FB, 3);                              /* kafa */
    yt_add(hf + 0.85f, hh - 0.05f, 0, 0.12f, 0.6f, 0.62f, 0, 0, 120, 140, 170, 4);              /* yuz */
    yt_add(hf + 0.75f, hh + 0.65f, 0, 0.3f, 0.14f, 0.85f, 0, 0, 200, 210, 224, 4);              /* kas */
    for (int sg = -1; sg <= 1; sg += 2) yt_add(hf + 0.95f, hh + 0.25f, sg * 0.3f, 0.1f, 0.12f, 0.12f, 0, 0, yt.phase2 || yt.atk == 5 ? 255 : 120, yt.phase2 || yt.atk == 5 ? 50 : 220, yt.phase2 || yt.atk == 5 ? 40 : 255, 4); /* parlayan gozler (ofkede kirmizi) */
    yt_add(hf + 0.95f, hh - 0.55f - yt.jaw * 0.5f, 0, 0.2f, 0.18f, 0.48f, 0, 0, 60, 70, 92, 4);  /* cene */
    for (int sg = -1; sg <= 1; sg += 2) yt_add(hf + 1.1f, hh - 0.35f - yt.jaw * 0.3f, sg * 0.28f, 0.05f, 0.14f, 0.05f, 0, 0, 255, 255, 255, 4); /* disler */
    if (yt.sit > 0.5f) for (int sg = -1; sg <= 1; sg += 2) { /* oturan yeti: uyluklar yatay, baldirlar sarkik */
        yt_add(0.9f, 1.3f, sg * 0.85f, 1.0f, 0.32f, 0.7f, 0, 1.0f, 226, 232, 240, 0);
        yt_add(1.9f, 0.65f, sg * 0.85f, 0.5f, 0.65f, 0.6f, 0, 0, 214, 222, 234, 4);
        yt_add(2.3f, 0.3f, sg * 0.85f, 0.75f, 0.3f, 0.72f, 0, 0, 150, 168, 192, 4);
    } else for (int sg = -1; sg <= 1; sg += 2) { /* bacaklar */
        float ph = yt.walk * sg, sw = sinf(ph) * 0.9f * mv, lf = fmaxf(0, cosf(ph)) * 0.5f * mv;
        yt_add(-0.2f + sw * 0.6f, 1.6f, sg * 0.85f, 0.75f, 1.0f, 0.7f, 0, 1.2f, 226, 232, 240, 0);
        yt_add(0.3f + sw, 0.3f + lf, sg * 0.85f, 1.05f, 0.3f, 0.72f, 0, 0, 150, 168, 192, 4);
    }
    yt_detail(body, lean, hf, hh);
    /* kollar: ellerin hedef konumu duruma gore */
    float sh = body + 1.6f, rh_f, rh_h, rh_s = 1.8f, lh_f, lh_h, lh_s = -1.8f, phi = -60.0f * PI / 180.0f; int showclub = yt.club;
    float walkS = sinf(yt.walk) * 1.0f * mv;
    rh_f = 1.5f + lean + walkS; rh_h = 0.6f + fmaxf(0, cosf(yt.walk)) * 0.5f * mv; lh_f = 1.5f + lean - walkS; lh_h = 0.6f + fmaxf(0, -cosf(yt.walk)) * 0.5f * mv;
    if (yt.club) { rh_h = 1.0f; phi = -75.0f * PI / 180.0f; } /* sopa elde, yere dogru */
    if (yt.beatT > 0) { /* gogus vurma: eller dönüşümlü gogse */
        float b = sinf(yt.beatT * 22.0f);
        rh_f = 1.4f; rh_h = 3.9f + b * 0.9f; rh_s = 0.7f; lh_f = 1.4f; lh_h = 3.9f - b * 0.9f; lh_s = -0.7f; phi = 95.0f * PI / 180.0f; if (yt.club) rh_h += 1.2f;
    }
    if (yt.atk == 1 || yt.atk == 2 || (yt.atk == 5 && yt.ph >= 2)) { /* sopa savurma / yere vurus: sw -1 (arkada, yukari) .. +1 (one-asagi) */
        float u = (yt.sw + 1.0f) * 0.5f;
        rh_f = lerp(-0.5f, 3.9f, u); rh_h = lerp(7.8f, 0.7f, u); rh_s = 1.5f; phi = lerp(108.0f, -50.0f, u) * PI / 180.0f;
        lh_f = 1.2f + lean; lh_h = 3.6f; lh_s = -1.5f;
    }
    if (yt.atk == 5 && yt.ph == 1) { rh_f = 0.2f; rh_h = 7.6f; rh_s = 1.8f; phi = 115.0f * PI / 180.0f; } /* kosarken sopa havada */
    if (yt.atk == 3 && yt.phone > 0) { /* telefon: sol el kulakta */
        lh_f = lerp(1.5f, 1.0f + lean, yt.phone); lh_h = lerp(0.8f, 6.3f, yt.phone); lh_s = lerp(-1.8f, -0.8f, yt.phone);
    }
    if (yt.atk == 4) { /* bumerang */
        if (yt.club) { float u = clampf(yt.at / 0.5f, 0, 1); if (yt.ph == 0) { rh_f = lerp(1.4f, -0.8f, u); rh_h = lerp(1.0f, 6.6f, u); phi = lerp(-75.0f, 110.0f, u) * PI / 180.0f; } }
        else { rh_f = 3.1f; rh_h = 4.8f; rh_s = 1.6f; } /* sopa havada: el acik, yakalamaya hazir */
    }
    if (yt.hold > 0) { rh_f = 0.9f + lean; rh_h = 8.4f; rh_s = 1.9f; } /* yakaladi: eli havada bekler */
    if (yt.state == YT_FRIEND) { /* dost yeti pozlari */
        float wv = sinf(gt * 9.0f), tr = sinf(gt * 34.0f) * 0.25f;
        switch (yt.pose) {
        case PO_STARTLE: rh_f = lh_f = 1.0f; rh_h = 7.0f + tr; lh_h = 7.0f - tr; rh_s = 2.8f; lh_s = -2.8f; break; /* sasirdi: kollar havada, titrer */
        case PO_WAVE: rh_f = 1.4f; rh_h = 7.2f; rh_s = 2.2f + wv * 1.1f; break;
        case PO_REACH: rh_f = 3.4f; rh_h = 3.3f; rh_s = 0.6f; break;
        case PO_REACH2: rh_f = lh_f = 3.3f; rh_h = lh_h = 3.4f; rh_s = 0.9f; lh_s = -0.9f; break;
        case PO_SHRUG: rh_f = lh_f = 2.2f; rh_h = lh_h = 3.4f; rh_s = 2.7f; lh_s = -2.7f; break;
        case PO_STRETCH: rh_f = lh_f = 0.4f; rh_h = lh_h = 8.2f; rh_s = 1.6f; lh_s = -1.6f; break;
        case PO_OFFER: rh_f = 3.6f; rh_h = 3.4f + wv * 0.1f; rh_s = 0.5f; break;
        case PO_EAT: { float bt = 0.5f + 0.5f * sinf(gt * 14.0f); rh_f = 1.9f; rh_h = lerp(body + 1.2f, body + 2.3f, bt); rh_s = 0.3f; } break;
        case PO_STIR: rh_f = 2.3f + cosf(gt * 7.0f) * 0.3f; rh_h = 3.0f; rh_s = 0.4f + sinf(gt * 7.0f) * 0.4f; lh_f = 1.6f; lh_h = 2.4f; lh_s = -0.8f; break;
        default: break;
        }
    }
    if (yt.state == YT_ASK) {
        if (yt.askph < 2) { rh_f = lh_f = 3.0f; rh_h = lh_h = yt.askph ? 1.6f : 3.6f; rh_s = 1.0f; lh_s = -1.0f; }
        if (yt.askph >= 1) { /* bir eliyle vurdugun yeri tutar */
            float dx = yt.wx - yt.x, dz = yt.wz - yt.z, c = cosf(yt.yaw), sn = sinf(yt.yaw);
            lh_f = clampf(c * dx + sn * dz, 0.3f, 2.2f); lh_s = clampf(-sn * dx + c * dz, -1.6f, 1.6f); lh_h = clampf(yt.wy - yt.y, 1.0f, 6.5f);
        }
        if (yt.askph == 2) { rh_f = 3.6f; rh_h = 3.0f; rh_s = 0.6f; } /* diger eliyle hizla uzanir */
    }
    if (yt.state == YT_DYING) { float u = sm(clampf(yt.t / 2.5f, 0, 1)); rh_h = lerp(rh_h, 0.4f, u); lh_h = lerp(lh_h, 0.4f, u); }
    yt_limb(lean + 0.2f, sh, 1.95f, rh_f, rh_h, rh_s, 0.34f, FR - 8, FG - 6, FB - 2);
    yt_limb(lean + 0.2f, sh, -1.95f, lh_f, lh_h, lh_s, 0.34f, FR - 8, FG - 6, FB - 2);
    if (showclub) yt_clubdraw(rh_f, rh_h, rh_s, phi);
    if (yt.hmeat && yt.state == YT_FRIEND) yt_add(rh_f + 0.4f, rh_h + 0.35f, rh_s, 0.5f, 0.28f, 0.4f, 0, 0, yt.hmeat == 1 ? 232 : (yt.hmeat == 3 ? 240 : 160), yt.hmeat == 1 ? 130 : (yt.hmeat == 3 ? 200 : 92), yt.hmeat == 1 ? 140 : (yt.hmeat == 3 ? 70 : 52), 4); /* elindeki et */
    if (yt.atk == 3 && yt.phone > 0.3f) { /* telefon: kulakta */
        yt_add(lh_f + 0.15f, lh_h + 0.15f, lh_s + 0.05f, 0.1f, 0.38f, 0.2f, 0, 0, 26, 28, 34, 4);
        yt_add(lh_f + 0.26f, lh_h + 0.15f, lh_s + 0.05f, 0.02f, 0.3f, 0.15f, 0, 0, 120, 220, 255, 4);
    }
}
/* ---- isabet kureleri ---- */
static int yt_wall_ok(void); static int yt_home_ok(void); static void yt_throw(void); static int yt_door_open(void);
#define YT_BEDX (-3.6f) /* buyuk evde yatak bati duvarina dogru kaydi */
#define YT_KX 3.6f      /* ocak, masa, sandalyeler dogu duvarina dogru kaydi */
static int yt_furn_hit(float x, float y, float z, float hw, float h) {
    if (!mtn || cur_dim != 0 || !yt.ok) return 0;
    float cx = yt.ax + 0.5f, zb = yt.az - YT_R - 10.0f, y0 = YT_FLOORY + 1.0f;
    float bedh = yt.state == YT_SLEEP && yt_home_ok() ? 2.4f : 1.1f;
    float F[6][5] = { /* x0, x1, z0, z1, yukseklik */
        {-6.3f + YT_BEDX, -2.5f + YT_BEDX, 0.1f, 5.9f, bedh}, {4.2f + YT_KX, 6.2f + YT_KX, 0.2f, 1.8f, 1.6f}, {3.3f + YT_KX, 5.7f + YT_KX, 4.0f, 6.0f, 1.62f},
        {3.95f + YT_KX, 5.05f + YT_KX, 2.9f, 3.9f, 0.95f}, {3.95f + YT_KX, 5.05f + YT_KX, 6.1f, 7.1f, 0.95f},
        {5.68f + YT_KX, 6.12f + YT_KX, 0.13f, 0.57f, 10.0f}}; /* sonuncu: baca */
    for (int i = 0; i < 6; i++)
        if (x + hw > cx + F[i][0] && x - hw < cx + F[i][1] && z + hw > zb + F[i][2] && z - hw < zb + F[i][3] && y < y0 + F[i][4] && y + h > y0) return 1;
    if (y < y0 + 4.0f && y + h > y0 && z + hw > zb + 0.05f && z - hw < zb + 1.55f && fabsf(x - cx) + hw > 1.49f && fabsf(x - cx) - hw < 1.63f && yt_door_open()) return 1; /* acik kapi kanatlari */
    return 0;
}
static int yt_on_bed(float x, float y, float z) { /* uyuyan yetiye degiyor mu */
    if (yt.state != YT_SLEEP || !yt.ok || !yt_home_ok()) return 0;
    float dx = x - (yt.ax - 3.9f + YT_BEDX), dy = y - (YT_FLOORY + 2.8f), dz = z - (yt.az - YT_R - 7.5f);
    return dx * dx / 4 + dy * dy / 2 + dz * dz / 9 < 1.0f;
}
static int yt_target(float *out) {
    if (cur_dim != 0 || !mtn) return 0;
    float dx, dy, dz; look_dir(&dx, &dy, &dz);
    float ex = pl.x, ey = pl.y + eyeH, ez = pl.z;
    for (float t = 0.3f; t < 5.5f; t += 0.2f) {
        float px = ex + dx * t, py = ey + dy * t, pz = ez + dz * t;
        for (int i = 0; i < YT_NSN; i++) if (ysn[i].on && ysn[i].landed) {
            float ax = px - ysn[i].x, ay = py - (ysn[i].y + 1.2f), az = pz - ysn[i].z;
            if (ax * ax + ay * ay + az * az < 1.0f) { yt.aim = i; *out = t; return 1; }
        }
        if (yt.state == YT_SLEEP) { if (yt_on_bed(px, py, pz)) { yt.aim = -2; *out = t; return 1; } continue; }
        for (int i = 0; i < ytn; i++) {
            SDPart *p = &ytp[i];
            if (p->rad <= 0) continue;
            float ax = px - p->x, ay = py - p->y, az = pz - p->z;
            if (ax * ax + ay * ay + az * az < p->rad * p->rad) { yt.aim = -1; yt.wx = px; yt.wy = py; yt.wz = pz; *out = t; return 1; }
        }
    }
    return 0;
}
static void yt_snow_die(YSnow *s) { s->on = 0; for (int k = 0; k < 8; k++) spawn_particles((int)floorf(s->x), (int)floorf(s->y + k * 0.3f), (int)floorf(s->z), SNOW); snd_at(SN_HIT, s->x, s->y, s->z, 0.7f, 1.4f); }
/* pasif yetiye vurus sayisi (isaret 15..17; kayitla gelir) */
static int yt_strikes(void) { int n = 0; for (int i = 0; i < 3; i++) n += worlds[4][IDX(15 + i, 0, 0)] == GLOW; return n; }
static void yt_set_strikes(int n) { for (int i = 0; i < 3; i++) worlds[4][IDX(15 + i, 0, 0)] = i < n ? GLOW : AIR; }
static void yt_wake(void) { /* uyuyan yeti uyanir: yataktan dogrulur */
    yt.state = YT_FRIEND; yt.fph = FP_WAKE; yt.fT = 0; yt.gifted = 0; yt.pose = 0; yt.sit = 0; yt.seat = 0; yt.knockT = 0; yt.noise = 0; yt.rise = 0;
    yt.x = yt.ax + 0.5f - 4.4f + YT_BEDX; yt.z = yt.az - YT_R - 7.0f; yt.gy = YT_FLOORY + 2.1f; yt.y = yt.gy - 1.8f;
    snd(SN_ROAR, 0.9f, 1.5f); yt.shk = 0.5f;
}
static void yt_use_wake(void) { if (yt.state == YT_SLEEP && yt_home_ok()) { yt_wake(); yt.rise = 1.0f; sayw("YETI: HMM? NE VAR?"); } }
static int yt_aim_bed(void) { return yt.state == YT_SLEEP && yt.aim == -2; } /* nisan yataktaki yetide */
static void yt_poke(void) { /* pasifken vuruldu: 1 uyari, 2 sert uyari, 3 anahtari alip atar, 4 saldirir */
    if (yt.pokeT > 0) return;
    if (yt.state == YT_FRIEND && (yt.fph == FP_CHASE || yt.fph == FP_SNATCH || yt.fph == FP_TOSS)) return;
    yt.pokeT = 1.0f;
    int n = yt_strikes() + 1;
    if (n >= 4) { yt_set_strikes(0); yt_throw(); return; }
    yt_set_strikes(n);
    if (yt.state == YT_SLEEP) { yt_wake(); yt.rise = 1.0f; }
    yt.seat = 0; yt.sit = 0; yt.graw = yt.gcooked = yt.gfood = yt.gshiny = yt.ghair = 0;
    yt.fph = n == 3 ? FP_CHASE : FP_WARN; yt.fT = 0; yt.wp = n;
    yt.shk = 0.3f * n; snd(SN_ROAR, 0.5f + 0.2f * n, 1.5f - 0.3f * n);
    sayw(n == 1 ? "YETI: HEY! YAPMA!" : (n == 2 ? "YETI: SON UYARI! BIR DAHA VURMA!" : "YETI: YETTI ARTIK!"));
}
static void yt_noise(int x, int y, int z, float amt) { /* evin icindeki gurultu: birikince uyanir */
    if (!mtn || cur_dim != 0 || !yt.ok || yt.state != YT_SLEEP) return;
    int zw = yt.az - YT_R - 2;
    if (abs(x - yt.ax) > 12 || z < zw - 9 || z > zw || y < YT_FLOORY || y > YT_FLOORY + 11) return;
    if (z == zw && abs(x - yt.ax) <= 3 && yt_home_ok()) worlds[4][IDX(13, 0, 0)] = GLOW; /* duvarini kirman onu yok etmesin */
    if (!yt_home_ok()) return;
    yt.noise += amt;
    if (yt.noise >= 3.0f) { yt_wake(); yt.rise = 1.0f; sayw("YETI: NE BU GURULTU?!"); }
}
static void yt_dmg(float dmg, int aim) {
    if (aim >= 0 && aim < YT_NSN) { if (ysn[aim].on) { ysn[aim].hp -= dmg; if (ysn[aim].hp <= 0) {
            yt_snow_die(&ysn[aim]);
            int left = 0; for (int i = 0; i < YT_NSN; i++) left += ysn[i].on;
            if (!left && yt.state == YT_FIGHT && !yt.angry) { yt.angry = 1; snd(SN_ROAR, 1.0f, 0.8f); yt.shk = 1.0f; sayw("YETI SINIRLENDI!"); }
        } } return; }
    if (yt.state == YT_ASK) { if (yt.askph == 0) { yt.askph = 1; yt.askT = 0; snd(SN_ROAR, 0.8f, 1.5f); sayw("YETI: AH! ACIDI!"); } return; }
    if (yt.state == YT_FRIEND || (aim == -2 && yt.state == YT_SLEEP)) { yt_poke(); return; }
    if (yt.state != YT_FIGHT) return;
    if (yt.hold > 0) dmg *= 1.4f; /* eli havadayken acik */
    yt.hp -= dmg; yt.hurt = 0.16f;
    snd_at(SN_HIT, yt.x, yt.y + 4.0f, yt.z, 1.0f, 0.65f);
    if (yt.hp <= 0) {
        yt.hp = 0; yt.state = YT_DYING; yt.t = 0; yt.atk = 0; yt.club = 0; yt.hold = 0; yt.shk = 1.0f;
        for (int i = 0; i < YT_NSN; i++) if (ysn[i].on) yt_snow_die(&ysn[i]);
        memset(ybl, 0, sizeof(ybl)); memset(yic, 0, sizeof(yic));
        snd(SN_ROAR, 1.0f, 0.8f); snd(SN_RUMBLE, 1.0f, 0.5f);
        return;
    }
    if (!yt.phase2 && yt.hp <= YT_HP * 0.5f) { yt.phase2 = 1; yt.atk = 0; yt.cool = 1.6f; yt.beatT = 1.6f; yt.shk = 1.0f; snd(SN_ROAR, 1.0f, 1.3f); yt.club = 1; }
}
static void yt_hit(float dmg) { yt_dmg(dmg, yt.aim); }
static void yt_arrow(Arrow *a) {
    if (!mtn || cur_dim != 0) return;
    for (int i = 0; i < YT_NSN; i++) if (ysn[i].on && ysn[i].landed) {
        float dx = a->x - ysn[i].x, dy = a->y - (ysn[i].y + 1.2f), dz = a->z - ysn[i].z;
        if (dx * dx + dy * dy + dz * dz < 1.0f) { a->on = 0; yt_dmg(a->dmg, i); return; }
    }
    if (yt_on_bed(a->x, a->y, a->z)) { a->on = 0; yt_poke(); return; }
    if (yt.state == YT_SLEEP || yt.state == YT_DYING) return;
    for (int i = 0; i < ytn; i++) {
        SDPart *p = &ytp[i];
        if (p->rad <= 0) continue;
        float dx = a->x - p->x, dy = a->y - p->y, dz = a->z - p->z;
        if (dx * dx + dy * dy + dz * dz < p->rad * p->rad) { a->on = 0; yt_dmg(a->dmg, -1); return; }
    }
}
/* ---- duvar / arena ---- */
static int yt_wall_ok(void) { return yt.ok && gb(yt.ax, 11, yt.az - YT_R - 2) == DARKROCK; }
/* dost yeti kendi ev duvarini kirdiysa (isaret 13) duvar yokken de evinde yasamaya devam eder */
static int yt_home_ok(void) { return yt.ok && worlds[4][IDX(14, 0, 0)] != GLOW && (yt_wall_ok() || worlds[4][IDX(13, 0, 0)] == GLOW); }
static int yt_alive(void) { return yt.state != YT_DYING && (yt.state != YT_SLEEP || yt_home_ok()); }
static int yt_wall_left(void) { /* ev duvarindan (zindan duvari DEGIL) geriye blok kaldi mi */
    for (int y = YT_FLOORY + 1; y <= YT_FLOORY + 5; y++)
        for (int x = yt.ax - 3; x <= yt.ax + 3; x++) if (gb(x, y, yt.az - YT_R - 2) == DARKROCK) return 1;
    return 0;
}
static void yt_smash_wall(int hit) { /* hit 1..3: her vurusta delik buyur */
    int rx = hit, top = YT_FLOORY + 2 + hit, z = yt.az - YT_R - 2;
    worlds[4][IDX(13, 0, 0)] = GLOW;
    for (int y = YT_FLOORY + 1; y <= top; y++)
        for (int x = yt.ax - rx; x <= yt.ax + rx; x++)
            if (gb(x, y, z) == DARKROCK) { sb(x, y, z, AIR); if ((x + y) % 2 == 0) spawn_particles(x, y, z, DARKROCK); }
}
static void yt_wall_open(void) {
    yt.nrest = 0;
    for (int y = 9; y <= 13; y++)
        for (int x = yt.ax - 3; x <= yt.ax + 3; x++) {
            int z = yt.az - YT_R - 2;
            if (gb(x, y, z) == DARKROCK && yt.nrest < 48) { yt_ri[yt.nrest] = IDX(x, y, z); yt_rb[yt.nrest++] = DARKROCK; sb(x, y, z, AIR); if ((x + y) % 3 == 0) spawn_particles(x, y, z, DARKROCK); }
        }
}
static void yt_restore(void) {
    for (int i = 0; i < yt.nrest; i++) { int idx = yt_ri[i], x = idx % WX, z = (idx / WX) % WZ, y = idx / (WX * WZ); if (mtn && cur_dim == 0) sb(x, y, z, yt_rb[i]); else worlds[4][idx] = yt_rb[i]; }
    yt.nrest = 0;
}
static void yt_throw(void) { /* sinirlenir, yakalar, arenaya firlatir; sonra normal savas */
    yt_wall_open(); yt.state = YT_EMERGE; yt.t = 0; yt.hp = YT_HP; yt.club = 1; yt.grabT = 1.8f; yt.knockT = 0; yt.atk = 0; yt.ph = 0;
    yt.fph = 0; yt.pose = 0; yt.hmeat = 0; yt.sit = 0; yt.seat = 0; yt.yoff = 0; yt.graw = yt.gcooked = yt.gfood = yt.gshiny = 0;
    yt.x = yt.ax + 0.5f; yt.z = yt.az - YT_R - 5.5f; yt.y = YT_FLOORY + 1.0f; yt.yaw = PI * 0.5f;
    yt.shk = 1.0f; snd(SN_ROAR, 1.0f, 0.7f); sayw("YETI SENI YAKALADI!");
}
static void yt_cell(int x, int y, int z, u8 b) { if (x > 2 && x < WX - 3 && z > 2 && z < WZ - 3 && y > 3 && y < WY - 2) sb(x, y, z, b); }
static void yt_step(int x, int z, int fy) { /* merdiven dilimi: 3 genis zemin + 6 bos */
    for (int w = 0; w < 3; w++) { yt_cell(x, fy, z + w, PLANKS); for (int h = 1; h <= 6; h++) yt_cell(x, fy + h, z + w, AIR); }
    if (!(x & 3)) yt_cell(x, fy + 7, z + 1, GLOW);
}
static void yt_door(int open) { /* 3 genis x 4 yuksek kapi: kapali = tahta, acik = bos */
    for (int dx = -1; dx <= 1; dx++) for (int h = 1; h <= 4; h++) sb(yt.ax + dx, YT_FLOORY + h, yt.az - YT_R - 11, open ? AIR : PLANKS);
    float kx = pl.x - (yt.ax + 0.5f), kz = pl.z - (yt.az - YT_R - 10.0f);
    if (open && pl.y < YT_FLOORY + 5.0f && kz > -0.3f && kz < 1.9f && fabsf(fabsf(kx) - 1.56f) < 0.4f) pl.x = yt.ax + 0.5f + (kx < 0 ? -1.1f : 1.1f); /* kanadin icinde kalma */
    snd(SN_DOOR, 0.9f, open ? 0.8f : 0.6f);
}
static int yt_door_open(void) { return gb(yt.ax, YT_FLOORY + 1, yt.az - YT_R - 11) == AIR; }
static int yt_isdoor(int x, int y, int z) {
    return mtn && cur_dim == 0 && yt.ok && z == yt.az - YT_R - 11 && x >= yt.ax - 1 && x <= yt.ax + 1 && y > YT_FLOORY && y <= YT_FLOORY + 4;
}
static int yt_surf(int x, int z) { int y = WY - 2; while (y > 0 && (gb(x, y, z) == AIR || gb(x, y, z) == LEAVES || gb(x, y, z) == LOG)) y--; return y; }
static void yt_build(void) { /* odanin arkasi: buyuk kapi + disari cikan genis zikzak magara */
    int ax = yt.ax, zd = yt.az - YT_R - 11, x = ax + 2, fy = YT_FLOORY, dir = 1, z = zd - 3;
    for (int dx = -1; dx <= 1; dx++) for (int h = 1; h <= 4; h++) sb(ax + dx, fy + h, zd, PLANKS);
    for (int dx = -1; dx <= 1; dx++) { yt_step(ax + dx, zd - 3, fy); yt_step(ax + dx, zd - 6, fy); }
    for (int n = 0; n < 80 && fy < WY - 11; n++) {
        if (fy >= yt_surf(x, z) - 1) break;
        fy++; yt_step(x, z, fy);
        if (n % 16 == 15) { /* sahanlik, diger seride don */
            for (int k = 1; k <= 3; k++) { yt_step(x + dir * k, zd - 3, fy); yt_step(x + dir * k, zd - 6, fy); }
            x += dir; dir = -dir; z = z == zd - 3 ? zd - 6 : zd - 3;
        }
        x += dir;
    }
    for (int k = 0; k < 4; k++) { yt_step(x + dir * k, z, fy); for (int h = 7; h <= 9; h++) for (int w = 0; w < 3; w++) yt_cell(x + dir * k, fy + h, z + w, AIR); }
    for (int h = 1; h <= 6; h++) { yt_cell(x + dir, fy + h, z - 1, LOG); yt_cell(x + dir, fy + h, z + 3, LOG); } /* susu giris kemeri */
    for (int w = -1; w <= 3; w++) yt_cell(x + dir, fy + 7, z + w, PLANKS);
    yt_cell(x + dir, fy + 8, z - 1, GLOW); yt_cell(x + dir, fy + 8, z + 3, GLOW);
    worlds[4][IDX(10, 0, 0)] = GLOW;
}
static void yt_home_build(void) { /* evi buyutur: 23 genis x 8 derin x 10 yuksek (eski kayitlarda da) */
    int ax = yt.ax, zd = yt.az - YT_R - 11, zw = yt.az - YT_R - 2;
    for (int z = zd; z <= zw; z++)
        for (int x = ax - 12; x <= ax + 12; x++)
            for (int y = YT_FLOORY; y <= YT_FLOORY + 11; y++) {
                int dx = abs(x - ax), h = y - YT_FLOORY;
                if (dx <= 11 && z > zd && z < zw) { if (h == 0) yt_cell(x, y, z, STONE); else if (h <= 10) yt_cell(x, y, z, AIR); }
                if (dx <= 11 && z > zd && z < zw && h <= 10) continue;
                if (z == zw && dx <= 3 && h <= 5) continue; /* arena duvari */
                if (z == zd && dx <= 1 && h >= 1 && h <= 4) continue; /* kapi */
                u8 b = gb(x, y, z);
                if (b == AIR || is_water(b)) yt_cell(x, y, z, STONE); /* dis kabuk: bosluk kalmasin */
            }
    for (int k = -1; k <= 1; k++) { yt_cell(ax + k * 7, YT_FLOORY + 11, zd + 3, GLOW); yt_cell(ax + k * 7, YT_FLOORY + 11, zd + 6, GLOW); }
    worlds[4][IDX(9, 0, 0)] = GLOW;
}
static int yt_knock(int x, int y, int z) { /* L: disaridan kapiyi cal, iceriden ac / kapat */
    if (!yt_isdoor(x, y, z)) return 0;
    if (yt.state == YT_FRIEND || yt.state == YT_ASK) return 1; /* kapiyi yeti kendisi acip kapar */
    if (pl.z < z + 0.5f && yt.state == YT_SLEEP && yt_home_ok() && !yt_door_open()) {
        if (yt.knockT <= 0) { yt.knockT = 1.5f; snd(SN_WOOD, 1.0f, 0.8f); sayw("TAK TAK TAK..."); }
    } else if (fabsf(pl.z - (z + 0.5f)) > 0.9f) yt_door(!yt_door_open()); /* esikteyken kapanmaz */
    return 1;
}
static void yt_abort(void) { /* savas bitmeden cikildi / oldun / kayit alindi: yeti yeniden uyur, duvar geri gelir */
    if (yt.nrest > 0) yt_restore();
    int ax = yt.ax, az = yt.az, hy = yt.hy, ok = yt.ok, col = yt.col, sc = yt.scanned;
    yt_reset(); yt.ax = ax; yt.az = az; yt.hy = hy; yt.ok = ok; yt.col = col; yt.scanned = sc;
}
static void yt_reward(void) { /* yeti kuma dondu: arena merkezinde odul sandigi + cikis icin donen buz merdiveni */
    int cx = yt.ax, cz = yt.az, top = yt.hy, n = top - (YT_FLOORY + 1);
    gen_chest(cx, YT_FLOORY + 1, cz, 2);
    float la = 0;
    for (int k = 0; k < n; k++) { /* donen buz merdiveni: iki seritli, her basamak bir blok yukari (ziplayarak cikilir) */
        la = k * 0.22f;
        for (int w = 0; w < 2; w++) {
            float r = 5.0f + w * 1.0f;
            int x = cx + (int)floorf(cosf(la) * r + 0.5f), z = cz + (int)floorf(sinf(la) * r + 0.5f), y = YT_FLOORY + 1 + k;
            if (y < WY - 2) sb(x, y, z, ICE);
        }
    }
    for (int r = 5; r <= 9; r++) /* son basamaktan salonun yerinde kalan zeminine kopru */
        for (int w = -1; w <= 1; w++) {
            int x = cx + (int)floorf(cosf(la) * r - sinf(la) * w + 0.5f), z = cz + (int)floorf(sinf(la) * r + cosf(la) * w + 0.5f), y = top - 1;
            if (gb(x, y, z) == AIR) sb(x, y, z, ICE);
        }
    int ax = yt.ax, az = yt.az, hy = yt.hy, ok = yt.ok, col = yt.col, sc = yt.scanned;
    yt_reset(); yt.ax = ax; yt.az = az; yt.hy = hy; yt.ok = ok; yt.col = col; yt.scanned = sc;
    worlds[4][IDX(13, 0, 0)] = AIR; worlds[4][IDX(14, 0, 0)] = GLOW; /* yeti oldu */
    sayw("YETI YENILDI");
}
/* ---- coken salon ---- */
static void yt_collapse_update(float dt) {
    if (!yt.ok || yt.col) return;
    float dx = pl.x - (yt.ax + 0.5f), dz = pl.z - (yt.az + 0.5f);
    if (yt.coll == 0) {
        if (dx * dx + dz * dz < 7.0f * 7.0f && pl.y > yt.hy - 5.0f && pl.y < yt.hy + 3.0f && pl.ground) { yt.coll = 1; yt.collT = 0; snd(SN_RUMBLE, 1.0f, 0.5f); sayw("MAGARA COKUYOR!"); }
        return;
    }
    yt.collT += dt; yt.shk = fmaxf(yt.shk, 0.4f + 0.5f * clampf(yt.collT / 1.6f, 0, 1));
    if (rnd() % 3 == 0) spawn_particles(yt.ax + (int)(rnd() % 15u) - 7, yt.hy + 3, yt.az + (int)(rnd() % 15u) - 7, (rnd() & 1) ? ICE : STONE);
    if (yt.collT < 1.6f) return;
    for (int dz2 = -8; dz2 <= 8; dz2++) /* zemini arenaya kadar coker */
        for (int dx2 = -8; dx2 <= 8; dx2++) {
            if (dx2 * dx2 + dz2 * dz2 > 7.6f * 7.6f) continue;
            int x = yt.ax + dx2, z = yt.az + dz2;
            for (int y = yt.hy - 1; y > YT_FLOORY; y--) { u8 b = gb(x, y, z); if (b != AIR && b != BEDROCK) { sb(x, y, z, AIR); if (((x + y + z) & 7) == 0) spawn_particles(x, y, z, b); } }
        }
    yt.col = 1; yt.coll = 0; worlds[4][IDX(6, 0, 0)] = GLOW;
    yt.glideT = 0.6f; ylide = 1; yt.shk = 1.0f; snd(SN_BOOM, 1.0f, 0.5f);
}
/* ---- saldiri yardimcilari ---- */
static void yt_snowman(float px, float pz) {
    for (int i = 0; i < YT_NSN; i++) if (!ysn[i].on) {
        float d = sqrtf((px - yt.ax - 0.5f) * (px - yt.ax - 0.5f) + (pz - yt.az - 0.5f) * (pz - yt.az - 0.5f));
        ysn[i] = (YSnow){1, 0, px, yt_ceil(d) - 1.0f, pz, 0, 5.0f, 16.0f, 1.2f + rndf() * 1.2f, 0};
        return;
    }
}
static void yt_icicles(void) { /* tavandan dusecek sarkitlar: oyuncunun yakininda ve arenanin her yerinde */
    int n = yt.phase2 ? 9 : 5;
    for (int k = 0; k < n; k++)
        for (int i = 0; i < YT_NIC; i++) if (!yic[i].on) {
            float a = rndf() * 2 * PI, r = (k % 2 == 0) ? rndf() * 7.0f : rndf() * (YT_R - 4.0f);
            float x = (k % 2 == 0 ? pl.x : yt.ax + 0.5f) + cosf(a) * r, z = (k % 2 == 0 ? pl.z : yt.az + 0.5f) + sinf(a) * r;
            float d = sqrtf((x - yt.ax - 0.5f) * (x - yt.ax - 0.5f) + (z - yt.az - 0.5f) * (z - yt.az - 0.5f));
            if (d > YT_R - 3.0f) { x = yt.ax + 0.5f + (x - yt.ax - 0.5f) * (YT_R - 3.0f) / d; z = yt.az + 0.5f + (z - yt.az - 0.5f) * (YT_R - 3.0f) / d; d = YT_R - 3.0f; }
            yic[i] = (YIce){1, 0, x, yt_ceil(d) - 0.5f, z, 0, 0.5f + rndf() * 1.0f};
            break;
        }
}
static void yt_walk(float ang, float spd, float dt) {
    float nx = yt.x + cosf(ang) * spd * dt, nz = yt.z + sinf(ang) * spd * dt;
    float d = sqrtf((nx - yt.ax - 0.5f) * (nx - yt.ax - 0.5f) + (nz - yt.az - 0.5f) * (nz - yt.az - 0.5f));
    if (yt.state == YT_EMERGE || d < YT_R - 3.5f) { yt.x = nx; yt.z = nz; }
    yt.walk += dt * spd * 0.9f; yt.mvT = fminf(1.6f, spd / 4.5f);
}
static void yt_pick(float pd) {
    float r = rndf(); int a;
    if (pd < 9.0f) a = r < 0.45f ? 1 : (r < 0.7f ? 2 : (r < 0.88f ? 4 : 3));
    else a = r < 0.3f ? 4 : (r < 0.55f ? 3 : (r < 0.8f ? 2 : 1));
    if (a == yt.last && rndf() < 0.6f) a = (a % 4) + 1;
    yt.atk = yt.last = a; yt.at = 0; yt.ph = 0; yt.hit = 0; yt.nswing = 0; yt.nthrow = 0;
    yt.nmax = a == 1 ? (yt.phase2 ? 5 : 3) : (a == 4 ? (yt.phase2 ? 4 : 2) : (a == 3 ? (yt.phase2 ? 5 : 3) : 1));
    yt.sw = -1.0f; yt.phone = 0;
}

/* ================= DOST YETI: kapi calinca yavas yavas ziyaret ================= */
#define YT_CX (yt.ax + 0.5f)
#define YT_ZB (yt.az - YT_R - 10.0f)
#define YT_Y0 (YT_FLOORY + 1.0f)
#define YT_LEAVE_D 16.0f /* kapidan bu kadar uzaklasmadan (disarida) yeti kapiyi kapatmaz */
#define YT_FAR_D 26.0f
static int yt_seated(void) { return yt.seat; }
static float yt_gy(float x) { return YT_Y0 + (x < YT_CX - 2.6f + YT_BEDX ? 1.1f : 0.0f); } /* yatagin ustundeyse 1.1 yuksek */
static int yt_goto(float tx, float tz, float spd, float dt) { /* eve ozel yurume (arena sinirina bakmaz); vardiysa 1 */
    float dx = tx - yt.x, dz = tz - yt.z, d = sqrtf(dx * dx + dz * dz);
    yt.yaw = sd_turn(yt.yaw, atan2f(dz, dx), 6.0f * dt);
    if (d < 0.15f) return 1;
    float st = fminf(d, spd * dt);
    yt.x += dx / d * st; yt.z += dz / d * st;
    yt.walk += dt * spd * 0.9f; yt.mvT = fminf(1.6f, spd / 4.5f);
    return 0;
}
static int yt_gift_ready(void) {
    return mtn && cur_dim == 0 && yt.ok && yt.state == YT_FRIEND && yt.aim == -1 &&
           (yt.fph == FP_IDLE || yt.fph == FP_ASIDE || yt.fph == FP_WAVE || yt.fph == FP_RECV);
}
static int yt_gift(u8 id) { /* 1: kabul etti (esya harcanir) */
    if (!yt_gift_ready()) return 0;
    int k = 0;
    if (id == PORK) k = 1; else if (id == COOKED) k = 2;
    else if (id == APPLE || id == BREAD || id == CARROTI) k = 3;
    else if (id == INGOT_G || id == INGOT_I || id == DIAMOND || id == GOLD) k = 4;
    else if (id == KHAIR) {
        if (yt.ghair > 0) return 0;
        if (count_item(YKEY) > 0) { yt.fph = FP_SHRUG; yt.fT = 0; sayw("YETI: ANAHTAR ZATEN SENDE"); return 0; }
        k = 5;
    }
    if (!k) { yt.fph = FP_SHRUG; yt.fT = 0; sayw("YETI: HMM?"); snd(SN_ROAR, 0.5f, 1.6f); return 0; } /* ilgilenmez, esya geri kalir */
    if (yt.fph != FP_RECV) { yt.fph = FP_RECV; yt.fT = 0; }
    yt_set_strikes(0); yt.giftT = 1.4f; yt.gifted = 1; /* ust uste verilen hediyeler birlikte sayilir */
    if (k == 1) yt.graw++; else if (k == 2) yt.gcooked++; else if (k == 3) yt.gfood++; else if (k == 5) yt.ghair++; else yt.gshiny++;
    snd(SN_CLOTH, 0.8f, 1.2f);
    return 1;
}
static void yt_hold_pos(float *x, float *y, float *z) { /* yetinin kollarinda tuttugu yer */
    *x = yt.x + cosf(yt.yaw) * 2.4f; *z = yt.z + sinf(yt.yaw) * 2.4f; *y = yt.y + 2.4f + sinf(yt.walk * 2.0f) * 0.12f;
}
static void yt_friend(float dt) {
    float cx = YT_CX, zb = YT_ZB, y0 = YT_Y0;
    float door_d = sqrtf((pl.x - cx) * (pl.x - cx) + (pl.z - (zb - 0.5f)) * (pl.z - (zb - 0.5f)));
    int outside = pl.z < zb - 1.2f;
    float pa = atan2f(pl.z - yt.z, pl.x - yt.x), tLean = 0, tJaw = 0.1f, yo = 0, T;
    yt.fT += dt; T = yt.fT; yt.mvT = 0; yt.pose = 0; yt.hmeat = 0; yt.club = 0; yt.beatT = 0; yt.hold = 0; yt.grabT = 0; yt.atk = 0; yt.sw = -1.0f;
    if (yt.seat) { pl.x = cx + 4.5f + YT_KX; pl.z = zb + 6.6f; pl.y = y0 + 0.96f; pl.vx = pl.vy = pl.vz = 0; ylide = 1; yt.glideT = 0.3f; } /* sandalyede oturuyorsun */
    if ((yt.fph == FP_IDLE || yt.fph == FP_ASIDE) && ((outside && door_d > YT_LEAVE_D) || door_d > YT_FAR_D)) { yt.fph = FP_TOCLOSE; yt.fT = 0; T = 0; }
    switch (yt.fph) {
    case FP_WAKE: /* kapi calindi: yataginda sicrar, sasirir, 'wrorw?' */
        yt.x = cx - 4.4f + YT_BEDX; yt.z = zb + 3.0f; yt.gy = y0 + 1.1f;
        yo = -(1.0f - sm(clampf(T / 0.7f, 0, 1))) * 1.8f;
        yt.pose = PO_STARTLE; tJaw = 0.9f; tLean = -0.4f;
        yt.yaw = atan2f(zb - 0.5f - yt.z, cx - yt.x) + (T > 0.7f ? sinf((T - 0.7f) * 7.0f) * 0.35f : 0.0f);
        if (T >= 1.8f) { yt.fph = pl.z < zb - 1.0f ? FP_TODOOR : FP_ASIDE; yt.fT = 0; } /* iceriden uyandirildiysa kapiya gitmez */
        break;
    case FP_TODOOR: /* yataktan inip kapiya yuruyor */
        tLean = 0.2f;
        if (yt_goto(cx, zb + 2.2f, 3.6f, dt)) { yt.fph = FP_OPEN; yt.fT = 0; }
        break;
    case FP_OPEN: /* elini uzatip kapiyi acar */
        yt.yaw = sd_turn(yt.yaw, -PI * 0.5f, 5.0f * dt);
        yt.pose = (T > 0.3f && T < 1.3f) ? PO_REACH : PO_NONE;
        if (T >= 0.7f && !yt_door_open()) yt_door(1);
        if (T >= 1.5f) { yt.fph = FP_BACK; yt.fT = 0; }
        break;
    case FP_BACK: { /* kapidan geri geri cekilir: disaridan butun govdesi gorunsun */
        float was = yt.yaw;
        int arr = yt_goto(cx, zb + 6.2f, 3.0f, dt);
        yt.yaw = sd_turn(was, pa, 4.0f * dt);
        if (arr) { yt.fph = FP_WAVE; yt.fT = 0; }
        break; }
    case FP_WAVE: /* bizi gorur, el sallar */
        yt.yaw = sd_turn(yt.yaw, pa, 4.0f * dt);
        yt.pose = T > 0.6f ? PO_WAVE : PO_NONE; tJaw = T > 0.6f ? 0.5f : 0.2f;
        if (T - dt < 0.6f && T >= 0.6f) { sayw("YETI: HOS GELDIN!"); snd(SN_ROAR, 0.5f, 1.15f); }
        if (T >= 3.0f) {
            yt.fph = (worlds[4][IDX(12, 0, 0)] == GLOW && yt_wall_left()) ? FP_TOWALL : FP_ASIDE; yt.fT = 0; /* anahtar verilmis ama duvar duruyor */
        }
        break;
    case FP_ASIDE: /* kapidan yana cekilip bekler */
        if (yt_goto(cx + 1.2f, zb + 6.0f, 2.8f, dt)) { yt.fph = FP_IDLE; yt.fT = 0; }
        break;
    case FP_IDLE:
        yt.yaw = sd_turn(yt.yaw, pa, 3.0f * dt);
        break;
    case FP_TOCLOSE: /* uzaklastin: kapiyi kapatmaya yurur */
        tLean = 0.2f;
        if (outside && door_d < YT_LEAVE_D - 5.0f) { yt.fph = FP_ASIDE; yt.fT = 0; break; } /* geri geldin */
        if (yt_goto(cx, zb + 2.2f, 3.4f, dt)) { yt.fph = FP_CLOSE; yt.fT = 0; }
        break;
    case FP_CLOSE:
        yt.yaw = sd_turn(yt.yaw, -PI * 0.5f, 5.0f * dt);
        yt.pose = (T > 0.2f && T < 1.1f) ? PO_REACH : PO_NONE;
        if (T >= 0.6f && yt_door_open() && door_d > 3.0f) yt_door(0);
        if (T >= 1.3f) { if (!yt_door_open()) { yt.fph = FP_TOBED; yt.fT = 0; } else yt.fT = 0.6f; } /* kapida biri varsa bekler */
        break;
    case FP_TOBED: /* yatagina yurur */
        tLean = 0.2f;
        if (yt_goto(cx - 4.4f + YT_BEDX, zb + 3.0f, 3.4f, dt)) { yt.fph = FP_LIE; yt.fT = 0; snd(SN_ROAR, 0.35f, 0.5f); sayw("YETI: UAAAH..."); }
        break;
    case FP_LIE: /* esner, uzanir, yorgana gomulur, uyur */
        yt.yaw = sd_turn(yt.yaw, -PI * 0.5f, 3.0f * dt);
        tLean = -0.5f; tJaw = 0.9f; yt.pose = T < 1.0f ? PO_STRETCH : PO_NONE;
        yo = -sm(clampf((T - 0.8f) / 1.4f, 0, 1)) * 1.9f;
        if (T >= 2.4f) {
            if (!yt.gifted) yt.runs++; else yt.runs = 0; /* hediye verdiysen dost: cal-kac sayilmaz */
            yt.state = YT_SLEEP; yt.fph = FP_IDLE; yt.gifted = 0; yt.yoff = 0; ytn = 0;
            yt.graw = yt.gcooked = yt.gfood = yt.gshiny = 0;
            sayw("YETI UYUMAYA GITTI");
            return;
        }
        break;
    case FP_RECV: /* hediyeyi alir, bakar */
        yt.yaw = sd_turn(yt.yaw, pa, 5.0f * dt); yt.pose = PO_REACH; tJaw = 0.3f;
        yt.giftT -= dt;
        if (yt.giftT <= 0) {
            yt.fT = 0; yt.wp = 0;
            if (yt.ghair > 0) { yt.fph = FP_FEAR; sayw("YETI: HIIII! BU NE?!"); snd(SN_ROAR, 0.7f, 1.9f); }
            else if (yt.graw + yt.gcooked > 0) { yt.fph = FP_TOPLAYER; sayw("YETI: ET! GEL BURAYA!"); snd(SN_ROAR, 0.8f, 1.0f); }
            else if (yt.gfood > 0) yt.fph = FP_EATNOW;
            else { yt.fph = FP_HAPPY; sayw("YETI: PARLAK! PARLAK!"); snd(SN_ROAR, 0.7f, 1.4f); }
        }
        break;
    case FP_SHRUG: /* ilgilenmez: omuz silker */
        yt.yaw = sd_turn(yt.yaw, pa, 4.0f * dt); yt.pose = PO_SHRUG;
        if (T >= 1.6f) { yt.fph = FP_IDLE; yt.fT = 0; }
        break;
    case FP_HAPPY: /* parlak sey: ziplar, gogsune vurur */
        yt.yaw = sd_turn(yt.yaw, pa, 4.0f * dt); yo = fabsf(sinf(T * 9.0f)) * 0.9f; yt.beatT = 0.2f; tJaw = 0.8f;
        if (T >= 2.6f) { yt.graw = yt.gcooked = yt.gfood = yt.gshiny = 0; yt.fph = FP_IDLE; yt.fT = 0; }
        break;
    case FP_EATNOW: /* yiyecek: oldugu yerde yer */
        yt.yaw = sd_turn(yt.yaw, pa, 4.0f * dt); yt.pose = PO_EAT; yt.hmeat = 2;
        tJaw = 0.3f + 0.5f * (0.5f + 0.5f * sinf(T * 14.0f));
        if ((int)(T / 0.35f) != (int)((T - dt) / 0.35f)) snd(SN_EAT, 0.7f, 0.85f + rndf() * 0.3f);
        if (T >= 2.4f) { snd(SN_BURP, 0.7f, 0.8f); sayw("YETI: LEZZETLI!"); yt.graw = yt.gcooked = yt.gfood = yt.gshiny = 0; yt.fph = FP_IDLE; yt.fT = 0; }
        break;
    case FP_TOPLAYER: { /* ete sevinip sana dogru gelir */
        tLean = 0.4f;
        float tx = outside ? clampf(pl.x, cx - 1.0f, cx + 1.0f) : pl.x, tz = outside ? zb - 0.4f : pl.z;
        float ddx = pl.x - yt.x, ddz = pl.z - yt.z, pd = sqrtf(ddx * ddx + ddz * ddz);
        int arr = pd < 4.4f || T > 3.5f;
        if (!arr) arr = yt_goto(tx, tz, 4.2f, dt);
        yt.yaw = sd_turn(yt.yaw, pa, 6.0f * dt);
        if (arr) { yt.fph = FP_GRAB; yt.fT = 0; yt.sx0 = pl.x; yt.sy0 = pl.y; yt.sz0 = pl.z; }
        break; }
    case FP_GRAB: { /* iki eliyle tutup kaldirir */
        float hxp, hyp, hzp, u = sm(clampf(T / 0.9f, 0, 1));
        yt.yaw = sd_turn(yt.yaw, pa, 8.0f * dt); yt.pose = PO_REACH2; tJaw = 0.6f;
        yt_hold_pos(&hxp, &hyp, &hzp);
        pl.x = lerp(yt.sx0, hxp, u); pl.y = lerp(yt.sy0, hyp, u); pl.z = lerp(yt.sz0, hzp, u);
        pl.vx = pl.vy = pl.vz = 0; ylide = 1; yt.glideT = 0.3f;
        if (T >= 0.9f) { yt.fph = FP_CARRY; yt.fT = 0; yt.wp = 0; }
        break; }
    case FP_CARRY: { /* kucagina alip sandalyeye tasir */
        float hxp, hyp, hzp;
        yt.pose = PO_REACH2; tLean = 0.3f;
        if (yt.wp == 0) { if (yt_goto(cx + 1.6f, zb + 4.2f, 4.4f, dt)) yt.wp = 1; }
        else if (yt_goto(cx + 2.1f + YT_KX, zb + 6.6f, 4.4f, dt)) { yt.fph = FP_SETDOWN; yt.fT = 0; }
        yt_hold_pos(&hxp, &hyp, &hzp);
        pl.x = hxp; pl.y = hyp; pl.z = hzp; pl.vx = pl.vy = pl.vz = 0; ylide = 1; yt.glideT = 0.3f;
        break; }
    case FP_SETDOWN: { /* sandalyeye oturtur */
        float hxp, hyp, hzp, u = sm(clampf(T / 1.0f, 0, 1));
        yt.yaw = sd_turn(yt.yaw, 0.0f, 4.0f * dt); yt.pose = PO_REACH2;
        yt_hold_pos(&hxp, &hyp, &hzp);
        pl.x = lerp(hxp, cx + 4.5f + YT_KX, u); pl.y = lerp(hyp, y0 + 0.96f, u); pl.z = lerp(hzp, zb + 6.6f, u);
        pl.vx = pl.vy = pl.vz = 0; ylide = 1; yt.glideT = 0.3f;
        if (T >= 1.1f) {
            yt.seat = 1; yaw = 0.0f; pitch = 0.1f; /* yuzun masaya / yetinin sandalyesine donuk */
            yt.fT = 0; snd(SN_PLACE, 0.8f, 0.8f);
            if (yt.graw > 0) { yt.fph = FP_TOSTOVE; yt.wp = 0; sayw("YETI: OTUR, PISIRIYORUM!"); }
            else { yt.fph = FP_SERVE; yt.wp = 1; }
            yt.cookT = 1.6f + 0.6f * (float)(yt.graw > 5 ? 5 : yt.graw);
        }
        break; }
    case FP_TOSTOVE:
        tLean = 0.2f;
        if (yt.wp == 0) { if (yt_goto(cx + 1.8f + YT_KX, zb + 4.0f, 3.6f, dt)) yt.wp = 1; }
        else if (yt_goto(cx + 3.1f + YT_KX, zb + 1.3f, 3.6f, dt)) { yt.fph = FP_COOK; yt.fT = 0; }
        break;
    case FP_COOK: /* ciglerini ocakta pisirir */
        yt.yaw = sd_turn(yt.yaw, 0.0f, 5.0f * dt); yt.pose = PO_STIR; yt.hmeat = 1; tLean = 0.3f;
        if ((int)(T * 5.0f) != (int)((T - dt) * 5.0f)) spawn_particles((int)floorf(cx + 5.2f + YT_KX), (int)floorf(y0 + 2.2f), (int)floorf(zb + 1.1f), FIRE);
        if ((int)(T * 2.0f) != (int)((T - dt) * 2.0f)) snd(SN_IGNITE, 0.3f, 1.3f);
        if (T >= yt.cookT) { yt.fph = FP_SERVE; yt.fT = 0; yt.wp = 0; yt.served = 0; sayw("YETI: HAZIR!"); }
        break;
    case FP_SERVE: /* pismis eti sana uzatir */
        yt.hmeat = 2; tLean = 0.2f;
        if (yt.wp == 0) { if (yt_goto(cx + 1.8f + YT_KX, zb + 4.0f, 3.6f, dt)) yt.wp = 1; }
        else if (yt.wp == 1) { if (yt_goto(cx + 2.3f + YT_KX, zb + 5.8f, 3.6f, dt)) { yt.wp = 2; yt.fT = 0; yt.served = 0; } }
        else {
            yt.yaw = sd_turn(yt.yaw, pa, 5.0f * dt); yt.pose = PO_OFFER;
            if (!yt.served && T >= 0.9f) {
                int n = yt.graw + yt.gcooked, give = (n + 1) / 2; /* buyuk yarisi senin */
                if (add_item(COOKED, give) > 0) spawn_item(COOKED, pl.x, pl.y + 1.2f, pl.z, 0, 2.0f, 0, 0.3f);
                yt.served = 1; sayw("YETI: AL, SENIN ICIN!"); snd(SN_CLOTH, 0.8f, 1.0f);
            }
            if (yt.served) yt.hmeat = 0;
            if (T >= 2.2f) { yt.fph = FP_TOCHAIR; yt.fT = 0; yt.wp = 0; }
        }
        break;
    case FP_TOCHAIR: /* sandalyesine yurur, oturur */
        tLean = 0.2f;
        if (yt.wp == 0) { if (yt_goto(cx + 2.3f + YT_KX, zb + 2.9f, 3.4f, dt)) yt.wp = 1; }
        else if (yt.wp == 1) { if (yt_goto(cx + 4.5f + YT_KX, zb + 2.9f, 2.4f, dt)) { yt.wp = 2; yt.fT = 0; } }
        else {
            yt.yaw = sd_turn(yt.yaw, PI * 0.5f, 5.0f * dt); yt.sit = sm(clampf(T / 0.8f, 0, 1));
            if (T >= 0.9f) {
                int n = yt.graw + yt.gcooked, left = n - (n + 1) / 2; if (left < 1) left = 1;
                yt.cookT = 3.5f + 1.2f * (float)(left > 5 ? 5 : left);
                yt.fph = FP_SITEAT; yt.fT = 0; sayw("YETI: AFIYET OLSUN!");
            }
        }
        break;
    case FP_SITEAT: /* karsinda oturup yer */
        yt.yaw = sd_turn(yt.yaw, PI * 0.5f, 5.0f * dt); yt.sit = 1.0f; yt.pose = PO_EAT; yt.hmeat = 2;
        tJaw = 0.3f + 0.5f * (0.5f + 0.5f * sinf(T * 14.0f));
        if ((int)(T / 0.45f) != (int)((T - dt) / 0.45f)) snd(SN_EAT, 0.7f, 0.85f + rndf() * 0.3f);
        if (T >= yt.cookT) { snd(SN_BURP, 0.7f, 0.8f); yt.fph = FP_STAND; yt.fT = 0; }
        break;
    case FP_STAND:
        yt.sit = 1.0f - sm(clampf(T / 0.8f, 0, 1));
        if (T >= 0.5f && yt.seat) { yt.seat = 0; yt.glideT = 0.25f; sayw("YETI: SAGOL DOSTUM!"); snd(SN_ROAR, 0.5f, 1.1f); }
        if (T >= 0.9f) { yt.sit = 0; yt.graw = yt.gcooked = yt.gfood = yt.gshiny = 0; yt.fph = FP_ASIDE; yt.fT = 0; }
        break;
    case FP_FEAR: { /* sac: korkar, geri cekilir */
        yt.yaw = sd_turn(yt.yaw, pa, 8.0f * dt); yt.pose = PO_STARTLE; tJaw = 0.9f; tLean = -0.5f;
        if (T < 1.1f) {
            yt.x = clampf(yt.x - cosf(pa) * 3.2f * dt, cx - 5.0f, cx + 6.0f); yt.z = clampf(yt.z - sinf(pa) * 3.2f * dt, zb + 1.8f, zb + 8.0f);
            yt.walk -= dt * 2.9f; yt.mvT = 0.7f;
        }
        if (T >= 1.9f) { yt.fph = FP_CURIOUS; yt.fT = 0; }
        break; }
    case FP_CURIOUS: { /* merakla yavasca yaklasir, basini egip kokular */
        float ddx = pl.x - yt.x, ddz = pl.z - yt.z, dd = sqrtf(ddx * ddx + ddz * ddz) + 0.001f;
        yt.yaw = sd_turn(yt.yaw, pa + sinf(T * 5.0f) * 0.3f, 6.0f * dt);
        tLean = 0.9f; tJaw = 0.25f; yt.pose = T > 1.6f ? PO_REACH : PO_NONE;
        if (dd > 4.2f && T < 2.4f) {
            yt.x = clampf(yt.x + ddx / dd * 1.7f * dt, cx - 5.0f, cx + 6.0f); yt.z = clampf(yt.z + ddz / dd * 1.7f * dt, zb + 1.8f, zb + 8.0f);
            yt.walk += dt * 1.5f; yt.mvT = 0.5f;
        }
        if (T >= 3.2f) { yt.fph = FP_KEY; yt.fT = 0; yt.served = 0; }
        break; }
    case FP_KEY: /* anahtari uzatir */
        yt.yaw = sd_turn(yt.yaw, pa, 5.0f * dt); yt.pose = PO_OFFER; tLean = 0.3f;
        yt.hmeat = yt.served ? 0 : 3;
        if (!yt.served && T >= 1.0f) {
            yt.served = 1; yt.hmeat = 0;
            if (add_item(YKEY, 1) > 0) spawn_item(YKEY, pl.x, pl.y + 1.2f, pl.z, 0, 2.0f, 0, 0.3f);
            worlds[4][IDX(12, 0, 0)] = GLOW;
            sayw("YETI: ANAHTAR SENIN!"); snd(SN_CLOTH, 0.8f, 1.3f);
        }
        if (T >= 3.4f && T - dt < 3.4f) sayw("YETI: ARENA YOLUNU SANA ACAYIM");
        if (T >= 5.4f) {
            yt.ghair = 0; yt.served = 0; yt.fT = 0; yt.wp = 0;
            if (yt_wall_left()) yt.fph = FP_TOWALL;
            else if (yt.graw + yt.gcooked > 0) { yt.fph = FP_TOPLAYER; sayw("YETI: ET! GEL BURAYA!"); snd(SN_ROAR, 0.8f, 1.0f); }
            else yt.fph = FP_IDLE;
        }
        break;
    case FP_TOWALL: /* kendi evinin arena duvarina yurur */
        yt.club = 1; tLean = 0.2f;
        if (yt_goto(cx, zb + 4.8f, 3.2f, dt)) { yt.fph = FP_SMASH; yt.fT = 0; }
        break;
    case FP_SMASH: { /* sopayla uc vurusta duvari kirar */
        yt.yaw = sd_turn(yt.yaw, PI * 0.5f, 6.0f * dt);
        yt.club = 1; yt.atk = 1; tLean = 0.3f; tJaw = 0.6f;
        if (T < 3.6f) {
            float u = fmodf(T, 1.2f), up = u - dt;
            if (u < 0.75f) yt.sw = 1.0f - 2.0f * sm(clampf(u / 0.6f, 0, 1)); /* sopayi kaldirir */
            else yt.sw = -1.0f + 2.0f * sm(clampf((u - 0.75f) / 0.18f, 0, 1)); /* indirir */
            if (T < 0.6f) yt.sw = -sm(clampf(T / 0.6f, 0, 1));
            if (u >= 0.9f && up < 0.9f) {
                yt_smash_wall(1 + (int)(T / 1.2f));
                yt.shk = 1.0f; snd(SN_BOOM, 1.0f, 0.7f);
            }
        } else {
            yt_smash_wall(3);
            sayw("YETI: KARSIDAKI KARA DUVARI SEN KIR!"); snd(SN_ROAR, 0.8f, 1.1f);
            yt.atk = 0; yt.club = 0; yt.fT = 0;
            yt.fph = (yt.graw + yt.gcooked > 0) ? FP_TOPLAYER : FP_ASIDE;
        }
        break; }
    case FP_WARN: /* uyari: 1'de parmak sallar, 2'de gogsune vurup kukrer */
        yt.yaw = sd_turn(yt.yaw, pa, 8.0f * dt);
        if (yt.wp >= 2) { yt.beatT = T < 1.6f ? 0.2f : 0.0f; tJaw = 0.9f; tLean = 0.3f; yt.shk = fmaxf(yt.shk, T < 1.6f ? 0.35f : 0.0f); }
        else { yt.pose = PO_REACH; tJaw = 0.5f; }
        if (T >= (yt.wp >= 2 ? 2.4f : 1.8f)) { yt.fph = FP_ASIDE; yt.fT = 0; }
        break;
    case FP_CHASE: { /* uzerine yurur */
        float ddx = pl.x - yt.x, ddz = pl.z - yt.z;
        int arr = ddx * ddx + ddz * ddz < 4.4f * 4.4f || T > 2.5f;
        tLean = 0.5f; tJaw = 0.9f;
        if (!arr) arr = yt_goto(pl.x, pl.z, 5.5f, dt);
        if (arr) { yt.fph = FP_SNATCH; yt.fT = 0; yt.served = 0; yt.sx0 = pl.x; yt.sy0 = pl.y; yt.sz0 = pl.z; }
        break; }
    case FP_SNATCH: { /* tutar, havada anahtari geri alir */
        float hxp, hyp, hzp, u = sm(clampf(T / 0.9f, 0, 1));
        yt.yaw = sd_turn(yt.yaw, pa, 8.0f * dt); yt.pose = PO_REACH2; tJaw = 0.9f;
        yt_hold_pos(&hxp, &hyp, &hzp);
        pl.x = lerp(yt.sx0, hxp, u); pl.y = lerp(yt.sy0, hyp, u); pl.z = lerp(yt.sz0, hzp, u);
        pl.vx = pl.vy = pl.vz = 0; ylide = 1; yt.glideT = 0.3f;
        if (!yt.served && T >= 1.2f) {
            int k = count_item(YKEY);
            yt.served = 1;
            if (k > 0) { remove_item(YKEY, k); worlds[4][IDX(12, 0, 0)] = AIR; sayw("YETI: ANAHTARI GERI ALIYORUM!"); }
            else sayw("YETI: DEFOL EVIMDEN!");
            snd(SN_ROAR, 0.9f, 0.9f);
        }
        if (T >= 2.4f) { yt.fph = FP_TOSS; yt.fT = 0; yt.sx0 = pl.x; yt.sy0 = pl.y; yt.sz0 = pl.z; if (!yt_door_open()) yt_door(1); }
        break; }
    case FP_TOSS: { /* kapidan disari firlatir (hasar yok) */
        float u = clampf(T / 0.8f, 0, 1);
        yt.yaw = sd_turn(yt.yaw, -PI * 0.5f, 10.0f * dt); yt.pose = PO_REACH; tJaw = 0.7f;
        pl.x = lerp(yt.sx0, cx, u); pl.y = lerp(yt.sy0, y0, u) + sinf(u * PI) * 0.6f; pl.z = lerp(yt.sz0, zb - 3.9f, u);
        pl.vx = pl.vy = pl.vz = 0; ylide = 1; yt.glideT = 0.3f;
        if (u >= 1.0f) { yt.fph = FP_SLAM; yt.fT = 0; yt.gifted = 1; snd(SN_HIT, 0.9f, 0.6f); }
        break; }
    case FP_SLAM: /* kapiya yurur, yuzune kapatir, yatar */
        tLean = 0.2f;
        if (yt_goto(cx, zb + 2.2f, 4.0f, dt)) { yt.fph = FP_CLOSE; yt.fT = 0; }
        break;
    default: yt.fph = FP_IDLE; break;
    }
    yt.gy += (yt_gy(yt.x) - yt.gy) * fminf(1.0f, dt * 9.0f);
    yt.rise = fmaxf(0, yt.rise - dt * 2.0f);
    yt.y = yt.gy + yo - (yt.fph == FP_WAKE ? 0.0f : yt.rise * 1.8f);
    yt.lean += (tLean - yt.lean) * fminf(1.0f, dt * 6.0f);
    yt.jaw += (tJaw - yt.jaw) * fminf(1.0f, dt * 12.0f);
    yt.mv += (yt.mvT - yt.mv) * fminf(1.0f, dt * 8.0f);
    yt_calc();
}

/* ================= ZINDAN: yeti arenasinin tam karsisinda, kara duvarin arkasinda gizli buyuk kapi =================
 * Arenanin guney ucunda (yetinin karanli odasinin tam karsisi) kubbe seklinde kara duvar (KARA KAYA, kirilabilir) durur.
 * Hemen arkasinda 7x8'lik buyuk kapi (MUHUR TASI) vardir; yetinin verdigi YETI ANAHTARI ile acilir. Kapi cercevesi ve oda
 * kirilmaz kaya (BEDROCK) ile cevrilidir. Acilirken yeti uyarir; iceri girince kapi kapanir ve kilitlenir (icerden anahtarla acilir). */
#define YD_F YT_FLOORY
static int yd_ell(int dx, int y) { /* kubbe kesiti: yari genislik 8, yukseklik 11 */
    if (y < YD_F + 1 || y > YD_F + 11) return 0;
    float fy = (y - YD_F - 1 + 0.5f) / 11.0f, fx = dx / 8.4f;
    return fx * fx + fy * fy <= 1.0f;
}
static int yd_cell(int x, int y, int z) { /* -1: degistirme */
    int dx = x - yt.ax, dz = z - yt.az, ax_ = abs(dx);
    if (dz == 16) return yd_ell(dx, y) ? AIR : -1; /* kubbenin onu: arenaya acilir */
    if (dz >= 17 && dz <= 20) { /* kara duvar (kubbe) + etrafi kirilmaz kaya: yandan dolasilamaz */
        if (ax_ > 14 || y < YD_F || y > YD_F + 14) return -1;
        if (y >= YD_F + 1 && yd_ell(dx, y)) return (dz == 17 || dz == 18) ? DARKROCK : AIR;
        return BEDROCK;
    }
    if (dz == 21) {
        if (ax_ <= 3 && y >= YD_F + 1 && y <= YD_F + 8) return FRAME;
        if ((ax_ <= 10 && y >= YD_F && y <= YD_F + 9) || yd_ell(dx, y)) return BEDROCK;
        return -1;
    }
    if (dz >= 22 && dz <= 37 && ax_ <= 10 && y >= YD_F && y <= YD_F + 9) {
        if (dz < 37 && ax_ <= 9 && y >= YD_F + 1 && y <= YD_F + 8) return AIR;
        if (y == YD_F + 9 && ax_ == 6 && (dz == 26 || dz == 33)) return GLOW; /* tavanda iki sira isik */
        return BEDROCK;
    }
    return -1;
}
static void yd_build_step(void) { /* her karede bir z dilimi: PSP'de tek karede takilma olmasin */
    if (yd.bz < 16) yd.bz = 16;
    int z = yt.az + yd.bz;
    if (z > yt.az + 37 || z >= WZ - 6 /* MT_OV(4) kesisme seridinin disinda kal */) { worlds[4][IDX(11, 0, 0)] = GLOW; return; }
    for (int x = yt.ax - 14; x <= yt.ax + 14; x++)
        for (int y = YD_F; y <= YD_F + 14; y++) { int b = yd_cell(x, y, z); if (b >= 0 && x > 2 && x < WX - 3) sb(x, y, z, (u8)b); }
    yd.bz++;
}
static int yd_isdoor(int x, int y, int z) {
    return mtn && cur_dim == 0 && yt.ok && z == yt.az + 21 && abs(x - yt.ax) <= 3 && y >= YD_F + 1 && y <= YD_F + 8;
}
static void yd_use(void) {
    if (yd.st != 0) return;
    if (count_item(YKEY) <= 0) { sayw("KILITLI! YETIDEN ANAHTAR GEREKLI"); snd(SN_CLICK, 0.8f, 0.7f); return; }
    yd.st = 1; yd.t = 0; snd(SN_RUMBLE, 1.0f, 0.7f);
    if (pl.z > yt.az + 21.5f || !yt_alive()) sayw("KILIT ANAHTARLA ACILDI");
    else { sayw("YETI: DIKKAT! GIRERSEN KAPIYI KILITLERIM!"); snd(SN_ROAR, 0.7f, 0.7f); }
}
static void yd_update(float dt) {
    if (worlds[4][IDX(11, 0, 0)] != GLOW) { yd_build_step(); return; }
    int zd = yt.az + 21, ax = yt.ax;
    float cx = ax + 0.5f;
    if (!yd.scanned) { /* kapi durumu bloklardan okunur (kayitla gelir) */
        int nf = 0; yd.scanned = 1;
        for (int k = 1; k <= 8; k++) nf += gb(ax, YD_F + k, zd) == FRAME;
        yd.st = nf == 0 ? 2 : (nf == 8 ? 0 : 3); yd.armed = 0;
    }
    if (yd.st == 1 || yd.st == 3) {
        yd.t += dt;
        float step = yd.st == 1 ? 0.22f : 0.18f;
        if (yd.t >= step) {
            int hold = 0;
            if (yd.st == 3 && fabsf(pl.x - cx) < 3.9f && pl.z > zd - 0.6f && pl.z < zd + 1.6f && pl.y < YD_F + 9.0f) hold = 1; /* kapida biri varsa indirmez */
            if (!hold) {
                yd.t = 0; int y = -1;
                if (yd.st == 1) { for (int k = 1; k <= 8; k++) if (gb(ax, YD_F + k, zd) == FRAME) { y = YD_F + k; break; } }
                else { for (int k = 8; k >= 1; k--) if (gb(ax, YD_F + k, zd) != FRAME) { y = YD_F + k; break; } }
                if (y < 0) { yd.st = yd.st == 1 ? 2 : 0; yd.armed = 0; }
                else {
                    for (int x = ax - 3; x <= ax + 3; x++) { sb(x, y, zd, yd.st == 1 ? AIR : FRAME); if (!(x & 1)) spawn_particles(x, y, zd, yd.st == 1 ? STONE : FRAME); }
                    snd_at(SN_STONE, cx, (float)y, (float)zd, 0.9f, 0.6f);
                    yt.shk = fmaxf(yt.shk, 0.2f);
                }
            }
        }
    } else if (yd.st == 2) {
        if (pl.z < zd - 0.5f) yd.armed = 1; /* disaridayken kurulur */
        if (yd.armed && yt_alive() && count_item(YKEY) > 0 && fabsf(pl.x - cx) < 9.5f && pl.z > zd + 2.0f && pl.y < YD_F + 10.0f) { /* iceri girdin: yeti kilitler */
            yd.st = 3; yd.t = 0; yd.armed = 0; sayw("YETI: KAPIYI KILITLIYORUM!"); snd(SN_ROAR, 0.8f, 0.6f);
        }
    }
}
static void draw_yd(void) { /* buyuk kapinin susleri: altin bantlar, perçinler, kilit */
    if (worlds[4][IDX(11, 0, 0)] != GLOW) return;
    float cx = yt.ax + 0.5f, zf = yt.az + 20.96f;
    for (int b = 0; b < 2; b++) {
        int yy = YD_F + (b ? 6 : 3);
        if (gb(yt.ax, yy, yt.az + 21) != FRAME) continue;
        box(cx, yy + 0.5f, zf, 3.5f, 0.22f, 0.05f, 0, 190, 150, 48);
        for (int i = -3; i <= 3; i++) box(cx + i, yy + 0.5f, zf - 0.05f, 0.1f, 0.1f, 0.06f, 0, 236, 200, 92);
    }
    if (gb(yt.ax, YD_F + 5, yt.az + 21) == FRAME) {
        box(cx, YD_F + 4.9f, zf - 0.05f, 0.55f, 0.65f, 0.08f, 0, 212, 172, 56); /* kilit */
        box(cx, YD_F + 4.95f, zf - 0.14f, 0.09f, 0.2f, 0.03f, 0, 20, 20, 24);
        box(cx, YD_F + 5.2f, zf - 0.14f, 0.15f, 0.15f, 0.03f, 0, 20, 20, 24);
    }
    if (gb(yt.ax, YD_F + 8, yt.az + 21) == FRAME) box(cx, YD_F + 5.0f, zf, 0.04f, 3.9f, 0.05f, 0, 30, 30, 36); /* orta dikis */
}
static void yt_update(float dt) {
    if (yt.hurt > 0) yt.hurt -= dt;
    if (yt.pokeT > 0) yt.pokeT -= dt;
    yt.noise = fmaxf(0, yt.noise - dt * 0.4f);
    yt.shk = fmaxf(0, yt.shk - dt * 1.3f);
    if (!mtn || cur_dim != 0 || state == ST_DEAD) { if (yt.state != YT_SLEEP || yt.coll) yt_abort(); ylide = 0; return; }
    if (!yt.scanned) yt_scan();
    if (!yt.ok) return;
    if (worlds[4][IDX(10, 0, 0)] != GLOW) yt_build();
    if (worlds[4][IDX(9, 0, 0)] != GLOW) yt_home_build();
    yd_update(dt); /* zindan kapisi / insaat */
    if (ylide) { yt.glideT -= dt; if (yt.glideT <= 0 && pl.ground) ylide = 0; }
    yt_collapse_update(dt);
    /* kar topu, sarkit, kardan adam: yeti uyusa da guncellenir */
    for (int i = 0; i < YT_NSN; i++) if (ysn[i].on) {
        YSnow *s = &ysn[i];
        s->t -= dt;
        if (!s->landed) {
            s->vy -= 26.0f * dt; s->y += s->vy * dt;
            if (s->y <= YT_FLOORY + 1.0f) { s->y = YT_FLOORY + 1.0f; s->landed = 1; for (int k = 0; k < 6; k++) spawn_particles((int)floorf(s->x), YT_FLOORY + 1, (int)floorf(s->z), SNOW); snd_at(SN_HIT, s->x, s->y, s->z, 0.6f, 0.8f); }
        } else {
            s->yaw = atan2f(pl.z - s->z, pl.x - s->x);
            s->thr -= dt;
            float dx = pl.x - s->x, dz = pl.z - s->z, d = sqrtf(dx * dx + dz * dz) + 0.001f;
            if (s->thr <= 0 && d < 30.0f) { /* yavas kar topu */
                for (int j = 0; j < YT_NBL; j++) if (!ybl[j].on) {
                    float T = clampf(d / 8.5f, 0.5f, 3.0f);
                    ybl[j] = (YBall){1, s->x, s->y + 2.2f, s->z, dx / T, ((pl.y + 1.0f) - (s->y + 2.2f) + 0.5f * 7.0f * T * T) / T, dz / T, 6.0f};
                    break;
                }
                s->thr = yt.phase2 ? 2.0f : 2.6f; snd_at(SN_CLOTH, s->x, s->y, s->z, 0.5f, 1.6f);
            }
        }
        if (s->t <= 0) yt_snow_die(s);
    }
    for (int i = 0; i < YT_NBL; i++) if (ybl[i].on) {
        YBall *b = &ybl[i];
        b->life -= dt; b->vy -= 7.0f * dt; b->x += b->vx * dt; b->y += b->vy * dt; b->z += b->vz * dt;
        float dx = pl.x - b->x, dy = pl.y + 1.0f - b->y, dz = pl.z - b->z;
        if (dx * dx + dy * dy + dz * dz < 0.85f) { float d = sqrtf(b->vx * b->vx + b->vz * b->vz) + 0.001f; sd_hurt_player(2.5f, b->vx / d * 4.0f, b->vz / d * 4.0f); b->on = 0; spawn_particles((int)floorf(b->x), (int)floorf(b->y), (int)floorf(b->z), SNOW); }
        else if (solid_b(gb((int)floorf(b->x), (int)floorf(b->y), (int)floorf(b->z))) || b->life <= 0) { b->on = 0; spawn_particles((int)floorf(b->x), (int)floorf(b->y), (int)floorf(b->z), SNOW); }
    }
    for (int i = 0; i < YT_NIC; i++) if (yic[i].on) {
        YIce *c = &yic[i];
        if (c->delay > 0) { c->delay -= dt; if (rnd() % 4 == 0) { spawn_particles((int)floorf(c->x), YT_FLOORY + 1, (int)floorf(c->z), SNOW); spawn_particles((int)floorf(c->x), (int)floorf(c->y), (int)floorf(c->z), ICE); } continue; }
        c->vy -= 26.0f * dt; c->y += c->vy * dt;
        float dx = pl.x - c->x, dz = pl.z - c->z;
        if (!c->hit && dx * dx + dz * dz < 1.3f * 1.3f && pl.y < c->y + 0.6f && pl.y + 1.8f > c->y - 1.0f) { c->hit = 1; sd_hurt_player(5.0f, dx * 2.0f, dz * 2.0f); }
        if (c->y <= YT_FLOORY + 1.2f) { for (int k = 0; k < 7; k++) spawn_particles((int)floorf(c->x), YT_FLOORY + 1, (int)floorf(c->z), ICE); snd_at(SN_HIT, c->x, c->y, c->z, 0.8f, 1.6f); c->on = 0; }
    }
    /* ---- yeti ---- */
    float pdx = pl.x - yt.x, pdz = pl.z - yt.z, pd = sqrtf(pdx * pdx + pdz * pdz) + 0.001f, pa = atan2f(pdz, pdx);
    yt.mvT = 0;
    float hx = yt.ax + 0.5f, hzd = yt.az - YT_R - 10.5f, door_d = sqrtf((pl.x - hx) * (pl.x - hx) + (pl.z - hzd) * (pl.z - hzd));
    { /* ocak: yaninda / ustunde 3 saniyeden fazla kalirsan yakar */
        float dx = pl.x - (yt.ax + 5.7f + YT_KX), dz = pl.z - (yt.az - YT_R - 9.0f);
        if (dx * dx + dz * dz < 2.0f * 2.0f && pl.y > YT_FLOORY && pl.y < YT_FLOORY + 4.5f) {
            yt.hotT += dt;
            if (yt.hotT > 3.0f) { yt.burnT -= dt; if (yt.burnT <= 0) { yt.burnT = 0.8f; sd_hurt_player(1.5f, 0, 0); spawn_particles((int)floorf(pl.x), (int)floorf(pl.y) + 1, (int)floorf(pl.z), FIRE); sayw("YANIYORSUN!"); } }
        } else yt.hotT = yt.burnT = 0;
    }
    if (yt.state == YT_ASK) {
        float c = cosf(yt.yaw), sn = sinf(yt.yaw);
        yt.askT += dt; yt.club = 0; yt.hold = 0;
        if (yt.askph < 2) { pl.vx = pl.vy = pl.vz = 0; ylide = 1; yt.glideT = 0.3f; }
        if (yt.askph == 0) { /* havada tutup sorar */
            pl.x = yt.x + c * 4.0f; pl.z = yt.z + sn * 4.0f; pl.y = yt.y + 2.2f;
            if (yt.askT > 7.0f) { pl.y = yt.y; pl.z = yt.az - YT_R - 13.0f; yt_door(0); yt.state = YT_SLEEP; ytn = 0; yt.runs = 0; ylide = 0; sayw("YETI: BIR DAHA YAPMA!"); return; }
        } else if (yt.askph == 1) { /* yere birakir, vurulan yeri tutar */
            pl.x = yt.x + c * 4.0f; pl.z = yt.z + sn * 4.0f; pl.y = fmaxf(yt.y, yt.y + 2.2f - yt.askT * 8.0f);
            if (yt.askT > 1.6f) { yt.askph = 2; yt.askT = 0; ylide = 0; snd(SN_ROAR, 1.0f, 0.7f); }
        } else if (yt.askT > 0.5f) { /* sinirlenip hizla kapar ve firlatir */
            yt_throw(); yt.smash = 1; yt.grabT = 1.3f; yt.runs = 0;
            return;
        }
        yt_calc();
        return;
    }
    if (yt.grabT > 0) { /* yakaladi: once havada tutar, sonra firlatir */
        yt.grabT -= dt; yt.hold = 0.1f;
        float u = clampf(1.0f - yt.grabT / 1.1f, 0, 1);
        pl.x = hx; pl.y = yt.y + 3.0f * (1 - u) + sinf(u * PI) * 1.5f; pl.z = lerp(yt.z + 3.0f, yt.az + 2.0f, u);
        pl.vx = pl.vy = pl.vz = 0; ylide = 1; yt.glideT = 0.3f;
        if (yt.smash) { /* gectigi yerler ve dustugu yer kirilir */
            int r = yt.grabT <= 0 ? 3 : 1, bx = (int)floorf(pl.x), by = (int)floorf(pl.y), bz = (int)floorf(pl.z);
            for (int dx = -r; dx <= r; dx++) for (int dz = -r; dz <= r; dz++) for (int dy = (r == 3 ? -1 : 0); dy <= 2; dy++) {
                if (dx * dx + dz * dz > r * r || by + dy < YT_FLOORY || (by + dy == YT_FLOORY && dx * dx + dz * dz > 4)) continue;
                u8 b = gb(bx + dx, by + dy, bz + dz);
                if (b != AIR && b != BEDROCK) { sb(bx + dx, by + dy, bz + dz, AIR); if (!((dx + dy + dz) & 3)) spawn_particles(bx + dx, by + dy, bz + dz, b); }
            }
            if (yt.grabT <= 0) { yt.smash = 0; yt.shk = 1.0f; }
        }
        if (yt.grabT <= 0) { yt.hold = 0; sd_hurt_player(3.0f, 0, 0); snd(SN_BOOM, 0.8f, 1.0f); }
        yt_calc();
        return;
    }
    if (yt.state == YT_FRIEND) { yt_friend(dt); return; } /* dost ziyaret: yavas yavas animasyonlu */
    if (yt.state == YT_SLEEP) {
        if (yt_home_ok()) {
            if (yt.knockT > 0) { float kb = yt.knockT; yt.knockT -= dt;
                if ((int)(kb * 2.0f) != (int)(yt.knockT * 2.0f) && yt.knockT > 0) snd(SN_WOOD, 1.0f, 0.8f); /* tak tak tak */
                if (yt.knockT <= 0) {
                if (yt.runs >= 3 && door_d < 30.0f) { /* cok cal-kac yaptin: kacsan da yakalar */
                    yt_door(1); yt.yaw = -PI * 0.5f;
                    yaw = PI; pitch = 0.1f; /* yuzun yetiye donuk */
                    yt.state = YT_ASK; yt.askph = 0; yt.askT = 0; yt.x = hx; yt.z = yt.az - YT_R - 6.0f; yt.y = YT_FLOORY + 1.0f;
                    snd(SN_ROAR, 1.0f, 0.9f); sayw("YETI: NE ISTIYORSUN?!");
                } else { /* once yataginda sasirir: 'wrorw?' ... sonra kapiyi acar */
                    yt_wake();
                    sayw("YETI: WRORW?");
                }
                return; } }
            yt.snore -= dt;
            if (yt.snore <= 0 && door_d < 18.0f) { yt.snore = 3.1f; snd_at(SN_ROAR, hx - 4.4f + YT_BEDX, YT_FLOORY + 3.0f, hzd + 2.0f, 0.35f, 0.4f); }
            if (yt_door_open() && door_d > 14.0f) yt_door(0);
        }
        float ddx = pl.x - (yt.ax + 0.5f), ddz = pl.z - (yt.az + 0.5f);
        if (yt.col && yt_wall_ok() && ddx * ddx + ddz * ddz < (YT_R - 1.0f) * (YT_R - 1.0f) && pl.y < YT_FLOORY + 14 && pl.y > YT_FLOORY - 1) {
            yt.wait += dt;
            if (yt.wait >= 2.2f) { /* duvar patlar, yeti cikar */
                yt_wall_open(); yt.state = YT_EMERGE; yt.t = 0; yt.hp = YT_HP; yt.club = 1;
                yt.x = yt.ax + 0.5f; yt.z = yt.az - YT_R - 6.5f; yt.y = YT_FLOORY + 1.0f; yt.yaw = PI * 0.5f;
                yt.shk = 1.0f; snd(SN_BOOM, 1.0f, 0.5f); snd(SN_ROAR, 1.0f, 0.7f);
                sayw("DUVAR PATLIYOR...");
            }
        } else yt.wait = 0;
        ytn = 0;
        return;
    }
    yt.t += dt;
    float tLean = 0, tJaw = 0.1f;
    if (yt.state == YT_EMERGE) {
        yt.yaw = sd_turn(yt.yaw, atan2f(yt.az + 0.5f - yt.z, yt.ax + 0.5f - yt.x), 2.0f * dt);
        if (yt.t > 0.8f) yt_walk(yt.yaw, 4.0f, dt);
        tLean = 0.5f; yt.shk = fmaxf(yt.shk, 0.3f);
        if (yt.t >= 2.8f || (yt.t > 1.2f && yt_los(yt.x, yt.y + 5.5f, yt.z, pl.x, pl.y + 1.4f, pl.z) && pd < 34.0f)) { yt.state = YT_RAGE; yt.t = 0; yt.beatT = 3.0f; snd(SN_ROAR, 1.0f, 1.0f); yt.shk = 1.0f; }
    } else if (yt.state == YT_RAGE) { /* gordu: sinirlenip gogsune vurur */
        yt.yaw = sd_turn(yt.yaw, pa, 3.0f * dt);
        yt.beatT = fmaxf(yt.beatT, 0.1f); tJaw = 0.9f; tLean = -0.2f; yt.shk = fmaxf(yt.shk, 0.25f + 0.25f * (sinf(yt.t * 22.0f) > 0));
        if (((int)(yt.t * 7.0f)) != ((int)((yt.t - dt) * 7.0f))) snd_at(SN_BOOM, yt.x, yt.y + 3.0f, yt.z, 0.8f, 0.9f);
        if (yt.t >= 3.0f) { yt.state = YT_FIGHT; yt.t = 0; yt.beatT = 0; yt.cool = 0.6f; snd(SN_ROAR, 1.0f, 1.2f); }
    } else if (yt.state == YT_FIGHT) {
        if (yt.cool > 0) yt.cool -= dt;
        float rage = yt.phase2 ? 1.2f : 1.0f;
        if (yt.beatT > 0) { yt.beatT -= dt; tJaw = 0.7f; }
        yt.sw += (-1.0f - yt.sw) * fminf(1.0f, dt * 8.0f);
        if (yt.angry && yt.club && (yt.atk == 0 || (yt.atk == 3 && yt.ph == 2))) { yt.angry = 0; yt.atk = 5; yt.ph = 0; yt.at = 0; yt.hit = 0; yt.hold = 0; yt.phone = 0; yt.cool = 0; yt.beatT = 0.8f; }
        if (yt.atk == 5) { /* OFKE: kukrer, kosar, sopayla bir tane gecirir */
            yt.at += dt; tJaw = 0.9f; tLean = 0.6f;
            if (yt.ph == 0) { yt.yaw = sd_turn(yt.yaw, pa, 6.0f * dt); tLean = -0.2f; if (yt.at >= 0.8f) { yt.ph = 1; yt.at = 0; yt.beatT = 0; } }
            else if (yt.ph == 1) { yt.yaw = sd_turn(yt.yaw, pa, 6.0f * dt); if (pd > 4.3f) yt_walk(pa, 12.0f, dt); if (pd <= 4.6f || yt.at > 3.0f) { yt.ph = 2; yt.at = 0; } }
            else if (yt.ph == 2) { if (yt.at < 0.35f) yt.yaw = sd_turn(yt.yaw, pa, 7.0f * dt); yt.sw = -sm(clampf(yt.at / 0.6f, 0, 1)); if (yt.at >= 0.6f) { yt.ph = 3; yt.at = 0; snd_at(SN_CLOTH, yt.x, yt.y + 4.0f, yt.z, 1.0f, 0.5f); } }
            else if (yt.ph == 3) {
                yt.sw = -1.0f + 2.0f * sm(clampf(yt.at / 0.16f, 0, 1));
                float fx = cosf(yt.yaw), fz = sinf(yt.yaw);
                if (!yt.hit && yt.at >= 0.08f && pd < 5.4f && (pdx * fx + pdz * fz) / pd > 0.15f && fabsf(pl.y - yt.y) < 3.0f) { sd_hurt_player(8.0f, fx * 13.0f, fz * 13.0f); yt.hit = 1; snd_at(SN_HIT, pl.x, pl.y, pl.z, 1.0f, 0.45f); }
                if (yt.at >= 0.16f) { yt.ph = 4; yt.at = 0; yt.shk = 1.0f; snd_at(SN_BOOM, yt.x + fx * 3.5f, yt.y, yt.z + fz * 3.5f, 0.9f, 0.9f); }
            } else { yt.sw = 1.0f; tLean = 0.3f; if (yt.at >= 1.0f) { yt.atk = 0; yt.cool = 1.2f; } }
        } else if (yt.atk == 0) { /* maymun gibi: kosarak, aralarda gogus vurup */
            yt.yaw = sd_turn(yt.yaw, pa, 3.2f * dt);
            if (yt.cool > 0.7f || pd > 8.0f) { if (pd > 7.0f) yt_walk(pa, (pd > 16.0f ? 8.0f : 5.8f) * rage, dt); tLean = pd > 7.0f ? 0.7f : 0.2f; }
            if (yt.cool > 0 && yt.cool < 0.9f && yt.beatT <= 0 && rndf() < dt * 1.5f) { yt.beatT = 0.8f; snd_at(SN_BOOM, yt.x, yt.y + 3.0f, yt.z, 0.7f, 1.1f); }
            if (yt.cool <= 0 && yt.beatT <= 0) yt_pick(pd);
        } else if (yt.atk == 1) { /* SOPA SAVURMA */
            yt.at += dt; tLean = 0.3f;
            float wind = yt.phase2 ? 0.4f : 0.55f;
            if (yt.ph == 0) { yt.yaw = sd_turn(yt.yaw, pa, 5.0f * dt); if (pd > 4.3f) yt_walk(pa, 7.5f * rage, dt); if (pd <= 4.3f || yt.at > 3.0f) { yt.ph = 1; yt.at = 0; yt.hit = 0; } }
            else if (yt.ph == 1) { if (yt.at < wind * 0.6f) yt.yaw = sd_turn(yt.yaw, pa, 7.0f * dt); yt.sw = -sm(clampf(yt.at / wind, 0, 1)); if (yt.at >= wind) { yt.ph = 2; yt.at = 0; snd_at(SN_CLOTH, yt.x, yt.y + 4.0f, yt.z, 1.0f, 0.5f); } }
            else if (yt.ph == 2) {
                yt.sw = -1.0f + 2.0f * sm(clampf(yt.at / 0.18f, 0, 1));
                if (!yt.hit && yt.at >= 0.08f) {
                    float fx = cosf(yt.yaw), fz = sinf(yt.yaw), d = pd;
                    if (d < 5.2f && (pdx * fx + pdz * fz) / d > 0.15f && fabsf(pl.y - yt.y) < 3.0f) { sd_hurt_player(6.0f, fx * 9.0f, fz * 9.0f); yt.hit = 1; snd_at(SN_HIT, pl.x, pl.y, pl.z, 1.0f, 0.55f); }
                }
                if (yt.at >= 0.18f) { yt.ph = 3; yt.at = 0; yt.shk = fmaxf(yt.shk, 0.3f); snd_at(SN_BOOM, yt.x + cosf(yt.yaw) * 3.5f, yt.y, yt.z + sinf(yt.yaw) * 3.5f, 0.7f, 1.2f); }
            } else {
                yt.sw = 1.0f; if (pd > 4.0f) yt_walk(pa, 5.0f, dt);
                if (yt.at >= (yt.phase2 ? 0.2f : 0.35f)) { yt.nswing++; if (yt.nswing < yt.nmax) { yt.ph = 1; yt.at = 0; yt.hit = 0; } else { yt.atk = 0; yt.cool = yt.phase2 ? 0.9f : 1.6f; } }
            }
        } else if (yt.atk == 2) { /* YERE VURUS: sarkitlar */
            yt.at += dt; tLean = 0.2f;
            if (yt.ph == 0) { if (yt.at < 0.55f) yt.yaw = sd_turn(yt.yaw, pa, 4.0f * dt); yt.sw = -sm(clampf(yt.at / 0.9f, 0, 1)); if (yt.at >= 0.9f) { yt.ph = 1; yt.at = 0; } }
            else if (yt.ph == 1) {
                yt.sw = -1.0f + 2.0f * sm(clampf(yt.at / 0.15f, 0, 1));
                if (yt.at >= 0.15f) { /* carpma: sok dalgasi + tavandan sarkit yagmuru */
                    float ix = yt.x + cosf(yt.yaw) * 3.6f, iz = yt.z + sinf(yt.yaw) * 3.6f, dx = pl.x - ix, dz = pl.z - iz, d = sqrtf(dx * dx + dz * dz) + 0.001f;
                    yt.shk = 1.0f; snd(SN_BOOM, 1.0f, 0.6f);
                    for (int k = 0; k < 14; k++) { float a = k * 0.45f; spawn_particles((int)floorf(ix + cosf(a) * 3.0f), YT_FLOORY + 1, (int)floorf(iz + sinf(a) * 3.0f), ICE); }
                    if (d < 6.5f && pl.y < YT_FLOORY + 2.2f) sd_hurt_player(4.0f, dx / d * 9.0f, dz / d * 9.0f);
                    yt_icicles(); yt.ph = 2; yt.at = 0;
                }
            } else { yt.sw = 1.0f; if (yt.at >= (yt.phase2 ? 0.9f : 1.4f)) { yt.atk = 0; yt.cool = yt.phase2 ? 0.8f : 1.5f; } }
        } else if (yt.atk == 3) { /* TELEFON: kardan adamlar */
            yt.at += dt; tJaw = 0.5f + 0.4f * sinf(yt.t * 18.0f);
            if (yt.ph == 0) { yt.yaw = sd_turn(yt.yaw, pa, 2.0f * dt); yt.phone = sm(clampf(yt.at / 0.5f, 0, 1)); if (yt.at >= 0.5f) { yt.ph = 1; yt.at = 0; } }
            else if (yt.ph == 1) { /* konusur */
                yt.phone = 1.0f;
                if (((int)(yt.at * 2.2f)) != ((int)((yt.at - dt) * 2.2f))) snd_at(SN_CLICK, yt.x, yt.y + 6.0f, yt.z, 0.8f, 2.0f);
                if (yt.at >= 2.0f) {
                    for (int k = 0; k < yt.nmax; k++) { float a = rndf() * 2 * PI, r = 5.0f + rndf() * 8.0f; float x = pl.x + cosf(a) * r, z = pl.z + sinf(a) * r; float d = sqrtf((x - yt.ax - 0.5f) * (x - yt.ax - 0.5f) + (z - yt.az - 0.5f) * (z - yt.az - 0.5f)); if (d > YT_R - 3.0f) { x = yt.ax + 0.5f + (x - yt.ax - 0.5f) * (YT_R - 3.0f) / d; z = yt.az + 0.5f + (z - yt.az - 0.5f) * (YT_R - 3.0f) / d; } yt_snowman(x, z); }
                    snd(SN_ROAR, 0.6f, 1.7f); yt.ph = 2; yt.at = 0;
                }
            } else { yt.phone = fmaxf(0, 1.0f - yt.at / 0.5f); if (yt.at >= 0.8f) { yt.atk = 0; yt.phone = 0; yt.cool = yt.phase2 ? 1.0f : 1.8f; } }
        } else if (yt.atk == 4) { /* BUMERANG */
            yt.at += dt; tLean = 0.0f;
            float hx = yt.x + cosf(yt.yaw) * 1.0f - sinf(yt.yaw) * 1.8f, hz = yt.z + sinf(yt.yaw) * 1.0f + cosf(yt.yaw) * 1.8f, hy = yt.y + 5.0f; /* el */
            if (yt.ph == 0) { /* kurulma */
                yt.yaw = sd_turn(yt.yaw, pa, 5.0f * dt);
                if (yt.at >= (yt.nthrow == 0 ? 0.5f : 0.35f)) {
                    yt.club = 0; yt.ph = 1; yt.at = 0; yt.hit = 0;
                    yt.sx = hx; yt.sz = hz; yt.cy = pl.y + 1.0f;
                    float dx = pl.x - hx, dz = pl.z - hz, d = sqrtf(dx * dx + dz * dz) + 0.001f, ext = clampf(d + 4.0f, 8.0f, 26.0f);
                    yt.tx = hx + dx / d * ext; yt.tz = hz + dz / d * ext; yt.cdur = clampf(ext / (yt.phase2 ? 22.0f : 18.0f), 0.55f, 1.6f); yt.cT = 0; yt.cspin = 0;
                    snd_at(SN_CLOTH, hx, hy, hz, 1.0f, 0.4f);
                }
            } else if (yt.ph == 1) { /* gidis: kavisli ucus */
                yt.yaw = sd_turn(yt.yaw, pa, 3.0f * dt);
                yt.cT += dt; yt.cspin += dt * 16.0f;
                float u = clampf(yt.cT / yt.cdur, 0, 1), px = lerp(yt.sx, yt.tx, u), pz = lerp(yt.sz, yt.tz, u);
                float dx = yt.tx - yt.sx, dz = yt.tz - yt.sz, dd = sqrtf(dx * dx + dz * dz) + 0.001f, side = sinf(u * PI) * 3.2f;
                yt.cx = px - dz / dd * side; yt.cz = pz + dx / dd * side; yt.cy = lerp(hy, pl.y + 1.0f, sm(clampf(u * 2.5f, 0, 1)));
                if (!yt.hit) { float ax = pl.x - yt.cx, ay = pl.y + 1.0f - yt.cy, az = pl.z - yt.cz; if (ax * ax + ay * ay + az * az < 1.5f * 1.5f) { sd_hurt_player(6.0f, dx / dd * 8.0f, dz / dd * 8.0f); yt.hit = 1; snd_at(SN_HIT, pl.x, pl.y, pl.z, 1.0f, 0.5f); } }
                if (u >= 1.0f) { yt.ph = 2; yt.sx = yt.cx; yt.sz = yt.cz; yt.tz = yt.cy; yt.cT = 0; yt.hit = 0; }
            } else if (yt.ph == 2) { /* donus: eline geri */
                yt.yaw = sd_turn(yt.yaw, pa, 2.0f * dt);
                yt.cT += dt; yt.cspin += dt * 16.0f;
                float u = clampf(yt.cT / yt.cdur, 0, 1), side = -sinf(u * PI) * 3.2f;
                float dx = hx - yt.sx, dz = hz - yt.sz, dd = sqrtf(dx * dx + dz * dz) + 0.001f;
                yt.cx = lerp(yt.sx, hx, u) - dz / dd * side; yt.cz = lerp(yt.sz, hz, u) + dx / dd * side; yt.cy = lerp(yt.tz, hy, sm(u));
                if (!yt.hit) { float ax = pl.x - yt.cx, ay = pl.y + 1.0f - yt.cy, az = pl.z - yt.cz; if (ax * ax + ay * ay + az * az < 1.5f * 1.5f) { sd_hurt_player(6.0f, -dz / dd * 8.0f, dx / dd * 8.0f); yt.hit = 1; snd_at(SN_HIT, pl.x, pl.y, pl.z, 1.0f, 0.5f); } }
                if (u >= 1.0f) { yt.club = 1; yt.nthrow++; yt.ph = 3; yt.at = 0; snd_at(SN_HIT, hx, hy, hz, 0.8f, 1.8f); }
            } else { /* yakalandi */
                yt.yaw = sd_turn(yt.yaw, pa, 3.0f * dt);
                if (yt.nthrow < yt.nmax) { if (yt.at >= 0.3f) { yt.ph = 0; yt.at = 0; } }
                else { yt.hold = yt.phase2 ? 2.2f : 3.0f; yt.atk = 0; yt.cool = (yt.phase2 ? 1.0f : 1.6f) + yt.hold; } /* eli havada bekler */
            }
        }
        if (yt.hold > 0) yt.hold -= dt;
    } else { /* YT_DYING */
        yt.shk = fmaxf(yt.shk, 0.5f); tJaw = 0.9f;
        if (rnd() % 3 == 0) spawn_particles((int)floorf(yt.x + (rndf() - 0.5f) * 4.0f), (int)floorf(yt.y + rndf() * 5.0f), (int)floorf(yt.z + (rndf() - 0.5f) * 4.0f), SNOW);
        if (yt.t >= 3.0f) { yt_reward(); return; }
    }
    yt.lean += (tLean - yt.lean) * fminf(1.0f, dt * 6.0f);
    yt.jaw += (tJaw - yt.jaw) * fminf(1.0f, dt * 12.0f);
    yt.mv += (yt.mvT - yt.mv) * fminf(1.0f, dt * 8.0f);
    /* gogse / govdeye girilemez */
    if (yt.state != YT_DYING && pl.y + 1.8f > yt.y && pl.y < yt.y + 6.5f) {
        float c = cosf(yt.yaw), s = sinf(yt.yaw);
        for (int i = 0; i < 2; i++) {
            float f = i ? 0.9f : -0.4f, cx = yt.x + c * f, cz = yt.z + s * f, dx = pl.x - cx, dz = pl.z - cz, d = sqrtf(dx * dx + dz * dz), r = 2.7f;
            if (d >= r) continue;
            if (d < 0.01f) { dx = 1; dz = 0; d = 1; }
            pl.x = cx + dx / d * r; pl.z = cz + dz / d * r; pl.vx *= 0.5f; pl.vz *= 0.5f;
        }
    }
    yt_calc();
}
#define YT_GY (YT_FLOORY + 1.08f)
static void yt_wline(float x0, float z0, float x1, float z1) { /* yerde nabiz atan kirmizi cizgi */
    float dx = x1 - x0, dz = z1 - z0;
    int p = (int)(45 * (0.5f + 0.5f * sinf(gt * 18)));
    box((x0 + x1) * 0.5f, YT_GY, (z0 + z1) * 0.5f, sqrtf(dx * dx + dz * dz) * 0.5f, 0.05f, 0.11f, -atan2f(dz, dx), 210 + p, 25, 25);
}
static void yt_warc(float cx, float cz, float r, float a0, float a1, int n) {
    for (int i = 0; i < n; i++) {
        float a = lerp(a0, a1, (float)i / n), b = lerp(a0, a1, (float)(i + 1) / n);
        yt_wline(cx + cosf(a) * r, cz + sinf(a) * r, cx + cosf(b) * r, cz + sinf(b) * r);
    }
}
static void yt_wpath(float x0, float z0, float x1, float z1, float bend) { /* sopanin kavisli yolu: iki kenar cizgisi */
    float dx = x1 - x0, dz = z1 - z0, d = sqrtf(dx * dx + dz * dz) + 0.001f, nx = -dz / d, nz = dx / d, ox = 0, oz = 0;
    for (int i = 0; i <= 10; i++) {
        float u = i / 10.0f, side = sinf(u * PI) * bend, x = x0 + dx * u + nx * side, z = z0 + dz * u + nz * side;
        if (i) for (int sg = -1; sg <= 1; sg += 2) yt_wline(ox + nx * sg * 1.3f, oz + nz * sg * 1.3f, x + nx * sg * 1.3f, z + nz * sg * 1.3f);
        ox = x; oz = z;
    }
}
static void draw_yt_warn(void) {
    for (int i = 0; i < YT_NIC; i++) if (yic[i].on) yt_warc(yic[i].x, yic[i].z, 1.3f, 0, 2 * PI, 10); /* buzun dusecegi yer */
    for (int i = 0; i < YT_NBL; i++) if (ybl[i].on) { /* kar topunun inecegi yer */
        YBall *b = &ybl[i];
        float T = (b->vy + sqrtf(fmaxf(0, b->vy * b->vy + 14.0f * (b->y - YT_FLOORY - 1.0f)))) / 7.0f;
        yt_warc(b->x + b->vx * T, b->z + b->vz * T, 0.9f, 0, 2 * PI, 8);
    }
    if (yt.state != YT_FIGHT) return;
    if ((yt.atk == 1 && (yt.ph == 1 || yt.ph == 2)) || (yt.atk == 5 && (yt.ph == 2 || yt.ph == 3))) { /* sopa: onunde yelpaze */
        float R = yt.atk == 5 ? 5.4f : 5.2f, h = 1.42f, a = yt.yaw;
        yt_warc(yt.x, yt.z, R, a - h, a + h, 12);
        yt_wline(yt.x, yt.z, yt.x + cosf(a - h) * R, yt.z + sinf(a - h) * R);
        yt_wline(yt.x, yt.z, yt.x + cosf(a + h) * R, yt.z + sinf(a + h) * R);
    }
    if (yt.atk == 2 && yt.ph < 2) yt_warc(yt.x + cosf(yt.yaw) * 3.6f, yt.z + sinf(yt.yaw) * 3.6f, 6.5f, 0, 2 * PI, 24); /* yere vurus */
    if (yt.atk == 4) {
        float hx = yt.x + cosf(yt.yaw) - sinf(yt.yaw) * 1.8f, hz = yt.z + sinf(yt.yaw) + cosf(yt.yaw) * 1.8f;
        if (yt.ph == 0) {
            float dx = pl.x - hx, dz = pl.z - hz, d = sqrtf(dx * dx + dz * dz) + 0.001f, ext = clampf(d + 4.0f, 8.0f, 26.0f);
            yt_wpath(hx, hz, hx + dx / d * ext, hz + dz / d * ext, 3.2f);
        } else if (yt.ph == 1) yt_wpath(yt.sx, yt.sz, yt.tx, yt.tz, 3.2f);
        else if (yt.ph == 2) yt_wpath(yt.sx, yt.sz, hx, hz, -3.2f);
    }
}
static int yt_door_open(void);
static void draw_yt_home(void) { /* yetinin magarasi: yatak, ocak, masa, sandalye, susler */
    float cx = yt.ax + 0.5f, zb = yt.az - YT_R - 10.0f, y = YT_FLOORY + 1.0f;
    #define HB(dx, dy, dz, hx, hy, hz, r, g, b) box(cx + (dx), y + (dy), zb + (dz), hx, hy, hz, 0, r, g, b)
    /* kocaman yatak */
    HB(-4.4f + YT_BEDX, 0.35f, 3.0f, 1.9f, 0.35f, 2.9f, 110, 74, 44);
    HB(-4.4f + YT_BEDX, 0.85f, 3.0f, 1.75f, 0.18f, 2.75f, 236, 236, 230);
    HB(-4.4f + YT_BEDX, 1.08f, 3.8f, 1.82f, 0.1f, 1.95f, 180, 50, 50);
    HB(-4.4f + YT_BEDX, 1.2f, 1.0f, 1.3f, 0.2f, 0.55f, 250, 250, 255);
    HB(-4.4f + YT_BEDX, 1.4f, 0.15f, 1.9f, 1.4f, 0.15f, 92, 60, 36);
    /* ocak + tencere + baca */
    HB(5.2f + YT_KX, 0.8f, 1.0f, 1.0f, 0.8f, 0.8f, 70, 72, 80);
    HB(5.2f + YT_KX, 0.55f, 1.82f, 0.55f, 0.35f, 0.04f, 250, 130 + (int)(50 * sinf(gt * 9)), 30);
    HB(5.2f + YT_KX, 1.9f, 1.1f, 0.45f, 0.3f, 0.45f, 40, 42, 50);
    HB(5.9f + YT_KX, 5.8f, 0.35f, 0.22f, 4.2f, 0.22f, 55, 56, 62);
    /* masa, tabak, bardak */
    HB(4.5f + YT_KX, 1.5f, 5.0f, 1.2f, 0.12f, 1.0f, 150, 104, 62);
    for (int i = 0; i < 4; i++) HB(4.5f + YT_KX + ((i & 1) ? 1.0f : -1.0f), 0.7f, 5.0f + ((i & 2) ? 0.8f : -0.8f), 0.12f, 0.7f, 0.12f, 110, 74, 44);
    HB(4.2f + YT_KX, 1.67f, 4.8f, 0.35f, 0.05f, 0.35f, 235, 235, 240);
    HB(5.0f + YT_KX, 1.82f, 5.3f, 0.14f, 0.2f, 0.14f, 70, 140, 210);
    /* iki sandalye */
    for (int s = -1; s <= 1; s += 2) {
        float z = 5.0f + s * 1.6f;
        HB(4.5f + YT_KX, 0.85f, z, 0.55f, 0.1f, 0.5f, 130, 88, 52);
        HB(4.5f + YT_KX, 0.4f, z, 0.4f, 0.4f, 0.35f, 100, 66, 40);
        HB(4.5f + YT_KX, 1.65f, z + s * 0.45f, 0.55f, 0.75f, 0.08f, 130, 88, 52);
    }
    /* hali, raf, kavanozlar, tablolar */
    HB(0.0f, 0.03f, 4.0f, 2.6f, 0.02f, 2.4f, 140, 40, 60);
    HB(0.0f, 0.06f, 4.0f, 1.8f, 0.02f, 1.6f, 220, 180, 90);
    HB(3.2f, 2.6f, 0.25f, 1.6f, 0.08f, 0.25f, 110, 74, 44);
    for (int i = 0; i < 4; i++) HB(2.1f + i * 0.72f, 2.95f, 0.25f, 0.18f, 0.27f, 0.18f, 90 + i * 50, 180 - i * 30, 120 + i * 25);
    for (int s = -1; s <= 1; s += 2) {
        HB(s * 3.0f, 4.3f, 0.06f, 0.8f, 0.6f, 0.05f, 92, 60, 36);
        HB(s * 3.0f, 4.3f, 0.12f, 0.6f, 0.42f, 0.03f, 150, 200, 240);
        HB(s * 3.0f, 4.15f, 0.16f, 0.25f, 0.25f, 0.02f, 250, 252, 255);
        HB(s * 11.25f, 3.6f, 5.0f, 0.2f, 0.3f, 0.2f, 255, 214, 110); /* fener */
    }
    /* renkli sus zinciri */
    for (int i = -22; i <= 22; i++) HB(i * 0.5f, 5.6f - (1 - (i % 4 == 0)) * 0.25f, 0.15f, 0.13f, 0.16f, 0.1f, (i + 24) % 3 == 0 ? 230 : 60, (i + 24) % 3 == 1 ? 210 : 70, (i + 24) % 3 == 2 ? 240 : 60);
    /* 3x4 arka kapi: cerceve, iki kanat susu, celenk, fenerler */
    for (int s = -1; s <= 1; s += 2) {
        HB(s * 1.68f, 2.1f, 0.08f, 0.18f, 2.1f, 0.12f, 150, 104, 62);
        HB(s * 2.0f, 3.0f, 0.18f, 0.16f, 0.24f, 0.14f, 255, 214, 110);
    }
    HB(0.0f, 4.3f, 0.1f, 1.95f, 0.2f, 0.14f, 230, 188, 70);
    if (!yt_door_open()) for (int f = 0; f < 2; f++) { /* iki yuzde de susle */
        float z = f ? -1.04f : 0.04f;
        HB(0.0f, 2.0f, z, 0.04f, 2.0f, 0.03f, 90, 60, 36);
        for (int s = -1; s <= 1; s += 2) { HB(s * 0.75f, 1.0f, z, 0.55f, 0.7f, 0.025f, 176, 126, 78); HB(s * 0.22f, 1.9f, z, 0.1f, 0.1f, 0.08f, 240, 200, 70); }
        for (int i = 0; i < 10; i++) HB(cosf(i * PI / 5) * 0.55f, 3.0f + sinf(i * PI / 5) * 0.55f, z, 0.16f, 0.16f, 0.06f, (i & 1) ? 200 : 40, (i & 1) ? 40 : 140, 50);
    } else for (int s = -1; s <= 1; s += 2) HB(s * 1.56f, 2.0f, 0.8f, 0.07f, 2.0f, 0.75f, 150, 104, 62); /* acik kanatlar */
    #undef HB
}
/* uyuyan yeti: yatakta, horlar */
static void draw_yt_sleep(void) {
    float x = yt.ax + 0.5f - 4.4f + YT_BEDX, z = yt.az - YT_R - 10.0f, y = YT_FLOORY + 1.0f, br = 0.18f * sinf(gt * 2.0f);
    box(x, y + 1.7f + br * 0.5f, z + 3.0f, 1.25f, 0.6f + br * 0.5f, 1.4f, 0, 236, 240, 246);   /* govde */
    box(x, y + 1.55f, z + 4.7f, 1.5f, 0.3f, 1.0f, 0, 180, 50, 50);                              /* battaniye */
    box(x, y + 2.0f, z + 1.2f, 0.85f, 0.7f, 0.8f, 0, 240, 244, 250);                            /* kafa */
    box(x, y + 2.72f, z + 1.3f, 0.55f, 0.04f, 0.6f, 0, 120, 140, 170);                          /* yuz */
    box(x, y + 2.78f, z + 1.65f, 0.3f, 0.04f, 0.08f + br * 0.4f, 0, 50, 40, 60);                /* horlayan agiz */
    for (int s = -1; s <= 1; s += 2) {
        box(x + s * 0.25f, y + 2.78f, z + 1.05f, 0.14f, 0.02f, 0.04f, 0, 30, 30, 40);          /* kapali goz */
        box(x + s * 0.95f, y + 2.3f, z + 0.9f, 0.14f, 0.3f, 0.14f, 0, 214, 204, 186);          /* boynuz */
        box(x + s * 1.45f, y + 1.55f, z + 3.0f, 0.35f, 0.3f, 1.2f, 0, 226, 232, 240);          /* kol */
        box(x + s * 0.55f, y + 1.6f, z + 6.0f, 0.4f, 0.45f, 0.3f, 0, 150, 168, 192);           /* ayak */
    }
    for (int i = 0; i < 3; i++) { /* Z Z Z */
        float u = fmodf(gt * 0.35f + i / 3.0f, 1.0f), h = 0.12f + 0.2f * u, zx = x + u * 1.4f, zy = y + 3.3f + u * 2.4f;
        box(zx, zy + h, z + 1.4f, h, 0.05f, 0.05f, 0, 180, 220, 255);
        box(zx, zy - h, z + 1.4f, h, 0.05f, 0.05f, 0, 180, 220, 255);
        for (int k = -1; k <= 1; k++) box(zx + k * h * 0.6f, zy + k * h * 0.6f, z + 1.4f, 0.07f, 0.07f, 0.05f, 0, 180, 220, 255);
    }
}
static void draw_yt(void) {
    if (!mtn || cur_dim != 0 || !yt.ok) return;
    int any = yt.state != YT_SLEEP;
    if (!any) { /* uyuyorken yalnizca kardan adam / sarkit / kar topu olabilir */ }
    if (!in_view(yt.ax + 0.5f, YT_FLOORY + 8.0f, yt.az + 0.5f, 34.0f)) return;
    baton = 1;
    draw_yt_home();
    draw_yd();
    if (yt.state == YT_SLEEP && yt_home_ok()) draw_yt_sleep();
    if (any) {
        int fl = yt.hurt > 0 ? 55 : 0;
        for (int i = 0; i < ytn; i++) {
            SDPart *p = &ytp[i];
            if (p->hx <= 0) continue;
            int r = p->r + fl, g = p->g + fl, b = p->b + fl;
            box(p->x, p->y, p->z, p->hx, p->hy, p->hz, p->yw, r > 255 ? 255 : r, g > 255 ? 255 : g, b > 255 ? 255 : b);
        }
        if (yt.state == YT_FIGHT && yt.atk == 4 && !yt.club && (yt.ph == 1 || yt.ph == 2)) { /* ucan sopa */
            box(yt.cx, yt.cy, yt.cz, 1.7f, 0.28f, 0.28f, yt.cspin, 130, 92, 58);
            box(yt.cx, yt.cy, yt.cz, 0.5f, 0.45f, 0.5f, yt.cspin, 150, 120, 80);
        }
    }
    for (int i = 0; i < YT_NSN; i++) if (ysn[i].on) { /* kardan adam */
        YSnow *s = &ysn[i]; float c = cosf(s->yaw), sn = sinf(s->yaw);
        box(s->x, s->y + 0.55f, s->z, 0.55f, 0.55f, 0.55f, 0, 246, 249, 253);
        box(s->x, s->y + 1.45f, s->z, 0.42f, 0.42f, 0.42f, 0, 246, 249, 253);
        box(s->x, s->y + 2.1f, s->z, 0.3f, 0.3f, 0.3f, 0, 250, 252, 255);
        box(s->x + c * 0.32f, s->y + 2.05f, s->z + sn * 0.32f, 0.2f, 0.05f, 0.05f, -s->yaw, 240, 130, 30);   /* havuc burun */
        box(s->x, s->y + 2.5f, s->z, 0.26f, 0.16f, 0.26f, 0, 30, 30, 36);                                       /* sapka */
        box(s->x - sn * 0.55f, s->y + 1.6f, s->z + c * 0.55f, 0.05f, 0.05f, 0.4f, -s->yaw, 110, 80, 50);       /* kol */
        box(s->x + sn * 0.55f, s->y + 1.6f, s->z - c * 0.55f, 0.05f, 0.05f, 0.4f, -s->yaw, 110, 80, 50);
    }
    for (int i = 0; i < YT_NBL; i++) if (ybl[i].on) box(ybl[i].x, ybl[i].y, ybl[i].z, 0.2f, 0.2f, 0.2f, 0, 250, 252, 255); /* kar topu */
    for (int i = 0; i < YT_NIC; i++) if (yic[i].on && yic[i].delay <= 0) { /* dusen sarkit */
        box(yic[i].x, yic[i].y, yic[i].z, 0.28f, 0.9f, 0.28f, 0, 170, 214, 240);
        box(yic[i].x, yic[i].y - 0.9f, yic[i].z, 0.14f, 0.5f, 0.14f, 0, 200, 232, 250);
    }
    draw_yt_warn();
    bat_flush(); baton = 0;
}
static void draw_yt_hud(void) {
    if (!mtn || cur_dim != 0 || yt.state != YT_FIGHT) return;
    float f = clampf(yt.hp / YT_HP, 0, 1);
    int w = 220, x = (SCR_W - w) / 2, y = 16;
    ctext(SCR_W / 2, 4, 1, 0xFFFFFFFF, "YETI");
    rect(x - 2, y - 2, w + 4, 10, RGBA(0, 0, 0, 200));
    rect(x, y, w, 6, RGBA(30, 44, 62, 255));
    rect(x, y, (int)(w * f), 6, yt.phase2 ? RGBA(120, 200, 255, 255) : RGBA(200, 225, 245, 255));
    rect(x + w / 2, y - 2, 1, 10, RGBA(255, 255, 255, 120));
    if (yt.hold > 0) ctext(SCR_W / 2, 28, 1, 0xFF66DDFF, "ACIK!");
}

/* ================= DAG BOLGESI: haritanin kuzeye devami =================
 * Bu bir boyut DEGIL: yeryuzunun kuzey kenarindaki dag duvarinin devamidir. Dag tarafinda (kuzey) sinira yaklasinca ayni dag
 * kesintisiz surer: icerde ayri bir harita dizisi (worlds[4]) kullanilir ama gunduz / gece, mobun cikisi ve kamera aynen yeryuzu gibidir.
 * Iki harita MT_OV satir ortaktir (kesisme seridi); gecerken bu serit esitlenir, bu yuzden gecis gorunmez.
 * Burada: daha yuksek dag siralari, kar, buz (donmus goller, buzul), ormanli vadi, keciler ve bir buz magarasi var. */
#define MT_OV 4
static int mtn_nch, mtn_chp[4][3]; /* uretimde yerlestirilecek sandiklar */
static void mtn_carve(u8 *W, float cx, float cy, float cz, float r) { /* kure seklinde oyuk (suya komsu bloklara dokunmaz) */
    int x0 = (int)floorf(cx - r), x1 = (int)ceilf(cx + r), y0 = (int)floorf(cy - r), y1 = (int)ceilf(cy + r), z0 = (int)floorf(cz - r), z1 = (int)ceilf(cz + r);
    for (int z = z0; z <= z1; z++)
        for (int y = y0; y <= y1; y++)
            for (int x = x0; x <= x1; x++) {
                if (x < 3 || x >= WX - 3 || z < 3 || z >= WZ - 3 || y < 3 || y >= WY - 2) continue;
                float dx = x + 0.5f - cx, dy = y + 0.5f - cy, dz = z + 0.5f - cz;
                if (dx * dx + dy * dy + dz * dz >= r * r) continue;
                if (W[IDX(x + 1, y, z)] == WATER || W[IDX(x - 1, y, z)] == WATER || W[IDX(x, y + 1, z)] == WATER || W[IDX(x, y - 1, z)] == WATER ||
                    W[IDX(x, y, z + 1)] == WATER || W[IDX(x, y, z - 1)] == WATER) continue;
                W[IDX(x, y, z)] = AIR;
            }
}
/* dag haritasi: ornek resimden (ust = kuzey), 32x32 yukseklik */
static const u8 MTN_MAP[32 * 32] = {
    43,43,43,43,43,43,43,43,43,43,43,43,43,43,43,43,43,43,43,45,48,48,50,53,57,58,58,58,56,54,50,43,
    43,43,43,43,43,43,43,43,43,52,56,57,58,57,56,56,56,57,57,56,54,54,57,58,58,58,58,58,58,58,57,45,
    43,43,42,40,41,43,43,43,49,57,58,58,58,58,58,57,52,47,43,43,43,43,43,49,57,58,58,58,58,58,58,52,
    43,43,41,46,37,42,43,43,43,53,56,56,54,51,48,44,43,43,40,39,39,39,39,39,49,58,58,58,58,58,58,55,
    43,43,40,55,42,42,43,43,43,43,43,43,43,43,43,43,41,38,37,37,37,37,37,37,37,54,58,58,58,58,58,54,
    43,42,49,51,39,43,43,43,43,43,43,43,43,43,41,38,37,37,45,52,55,48,39,37,37,43,56,58,58,58,58,52,
    43,42,41,40,43,43,43,43,43,43,43,43,42,39,37,37,43,54,58,58,58,58,55,42,37,38,44,56,58,58,58,50,
    43,43,41,44,43,43,43,43,42,40,40,39,37,37,39,49,57,56,49,38,37,52,58,56,40,37,42,45,56,58,58,47,
    43,46,47,48,43,43,43,40,37,38,46,51,54,54,57,53,46,37,37,37,37,39,57,58,42,37,42,43,44,56,58,47,
    46,48,48,48,43,43,40,37,40,56,58,58,58,58,51,37,37,37,48,52,43,37,57,52,37,37,41,43,43,52,58,54,
    48,48,48,47,43,40,37,40,55,58,58,58,58,58,52,37,37,53,57,56,37,51,58,44,37,37,40,43,43,51,58,58,
    48,48,48,44,40,37,45,56,58,58,58,58,58,58,57,45,37,53,57,51,48,58,58,37,37,37,38,43,43,51,58,58,
    48,48,46,41,37,47,57,58,58,58,58,58,58,58,58,57,39,48,57,47,49,57,58,39,37,37,37,40,43,50,58,52,
    48,46,42,37,43,57,58,58,58,58,58,58,58,58,58,58,50,41,57,51,37,46,57,48,37,37,37,37,41,44,48,43,
    43,43,39,37,53,58,58,58,58,58,58,58,58,58,58,58,45,44,57,52,37,37,53,55,37,37,37,37,38,42,43,43,
    43,42,37,37,56,58,58,58,58,58,58,58,58,58,58,58,45,49,57,57,47,37,50,58,42,37,37,37,37,39,43,43,
    43,40,37,37,52,58,58,58,58,58,58,58,58,58,58,58,40,54,57,57,49,37,52,57,40,37,37,37,37,38,43,43,
    43,39,37,37,47,58,58,58,58,58,58,58,58,58,58,58,37,57,57,56,42,42,57,53,37,37,37,37,37,39,43,43,
    43,39,37,37,42,58,58,58,58,58,58,58,58,58,58,58,37,57,55,41,37,52,58,47,37,37,37,37,37,42,43,43,
    43,40,37,37,37,52,58,58,58,58,58,58,58,58,58,58,37,52,47,37,50,58,57,38,37,37,37,37,39,43,43,43,
    43,40,37,37,37,45,57,58,58,58,58,58,58,58,58,58,47,37,37,46,58,57,45,37,37,37,37,38,42,43,43,43,
    43,42,37,37,37,37,45,55,58,58,58,58,58,58,58,58,58,57,56,58,54,43,37,37,37,37,38,42,43,43,43,43,
    43,43,39,37,37,37,37,37,47,56,58,58,58,58,58,58,58,58,58,52,37,37,37,37,37,38,42,43,43,43,43,43,
    50,43,42,37,37,37,37,37,37,37,47,57,58,58,58,58,58,57,49,37,37,37,37,37,37,42,43,43,51,55,43,43,
    57,46,43,39,37,37,37,37,37,37,37,46,56,58,58,58,57,45,37,37,37,37,37,37,40,43,43,44,57,57,44,43,
    58,52,43,42,37,37,37,37,37,37,37,37,38,45,47,47,40,37,37,37,37,37,37,37,42,43,46,54,58,58,48,43,
    58,57,46,43,40,37,37,37,37,37,37,37,37,37,37,37,37,37,37,37,37,37,37,39,43,49,57,58,58,58,52,43,
    58,58,58,54,42,38,37,37,37,39,41,40,38,37,37,37,37,37,37,37,37,37,39,42,50,57,58,58,58,58,55,43,
    58,58,58,58,43,41,39,40,43,51,57,49,43,42,42,41,40,39,38,38,40,42,43,48,58,58,58,58,58,58,53,43,
    46,56,57,58,43,43,43,44,55,58,58,58,56,44,43,43,43,43,43,43,43,43,46,57,58,58,58,58,58,56,44,43,
    43,43,43,43,43,43,43,44,46,49,49,45,43,43,43,43,43,43,43,43,43,43,56,58,55,54,57,58,55,47,43,43,
    43,43,43,43,43,43,43,43,43,43,43,43,43,43,43,43,43,43,43,43,43,47,54,46,43,43,44,44,43,43,43,43};
#define CAVE_X 40
#define CAVE_Z 150
/* ---- maden magaralari: dar, duz kesitli, ahsap destekli galeriler; sonunda kucuk bir cevher odasi ---- */
#define MOUTH_N 7
#define MOUTH_LEN 18
static int mtn_mouths(u8 *W, const short *H, int hx, int hz) {
    static const int DX[4] = {1, -1, 0, 0}, DZ[4] = {0, 0, 1, -1};
    int mx[MOUTH_N], mz[MOUTH_N], n = 0;
    for (int tr = 0; tr < 20000 && n < MOUTH_N; tr++) {
        int x = 26 + (int)(rnd() % (unsigned)(WX - 52)), z = 26 + (int)(rnd() % (unsigned)(WZ - 52)), d = (int)(rnd() & 3);
        int ix = DX[d], iz = DZ[d], sx = -iz, sz = ix; /* iceri ve yan yon */
        int fy = H[x + WX * z];
#define HAT(a, s) H[(x + ix * (a) + sx * (s)) + WX * (z + iz * (a) + sz * (s))]
        if (fy < 36 || fy > WY - 14) continue;
        if (HAT(-3, 0) > fy + 1 || HAT(5, 0) < fy + 6 || HAT(10, 0) < fy + 6) continue; /* onu acik, arkasi kalin dag */
        if (HAT(4, 4) < fy + 4 || HAT(4, -4) < fy + 4) continue;
#undef HAT
        if (abs(x - hx) < 26 && abs(z - hz) < 26) continue;          /* buz salonu */
        if (abs(x - CAVE_X) < 30 && abs(z - CAVE_Z) < 34) continue;  /* yeti magarasi girisi */
        int near_ = 0;
        for (int k = 0; k < n; k++) if (abs(x - mx[k]) < 28 && abs(z - mz[k]) < 28) near_ = 1;
        if (near_) continue;
        mx[n] = x; mz[n] = z; n++;
        float ph = rndf() * 2 * PI;
        for (int a = -2; a <= MOUTH_LEN + 2; a++) {
            int room = a > MOUTH_LEN - 3, hw = room ? 3 : 1, ht = 3; /* ic genislik 2*hw+1, yukseklik 3 */
            int off = a > 2 ? (int)lrintf(sinf(a * 0.3f + ph) * 1.5f - sinf(2 * 0.3f + ph) * 1.5f) : 0;
            int prop = !room && a >= 0 && a % 4 == 0; /* ahsap destek */
            for (int l = -hw - 1; l <= hw + 1; l++)
                for (int u = -1; u <= ht; u++) {
                    int bx = x + ix * a + sx * (l + off), bz = z + iz * a + sz * (l + off), by = fy + 1 + u;
                    if (bx < 3 || bx >= WX - 3 || bz < 3 || bz >= WZ - 3 || by < 3 || by >= WY - 2) continue;
                    u8 *b = &W[IDX(bx, by, bz)];
                    int side = abs(l) > hw;
                    if (u < 0) { if (!side && *b == AIR) *b = STONE; }            /* duz zemin */
                    else if (prop && (u == ht || side)) *b = (u == ht) ? PLANKS : LOG;
                    else if (!side && u < ht) *b = AIR;
                    else if (*b == STONE && rnd() % 7 == 0) *b = (rnd() % 3) ? COAL : IRON; /* duvarda cevher */
                }
        }
        int gx = x + ix * MOUTH_LEN, gz = z + iz * MOUTH_LEN; /* odanin ortasinda isik */
        if (gx > 3 && gx < WX - 4 && gz > 3 && gz < WZ - 4) W[IDX(gx, fy + 1, gz)] = GLOW;
    }
    return n;
}
/* ---- YETI MAGARASI GIRISI: karanlik dunya kapisinin yamaci gibi dogal kaya; icinde yuksek, duzensiz bir kemer ---- */
#define YM_H 10      /* kemer yuksekligi */
#define YM_DEPTH 16  /* giris tunelinin boyu */
static u8 ym_rock(int x, int y, int z) { return vn3(x * 0.37f, y * 0.45f, z * 0.37f) > 0.67f ? DARKROCK : ROCK; }
/* kaya topagi: yalnizca bosluga eklenir */
static void ym_boulder(u8 *W, int cx, int cy, int cz, float r) {
    for (int z = cz - 3; z <= cz + 3; z++)
        for (int y = cy - 2; y <= cy + 3; y++)
            for (int x = cx - 3; x <= cx + 3; x++) {
                float dx = (float)(x - cx), dy = (y - cy) * 1.3f, dz = (float)(z - cz);
                if (sqrtf(dx * dx + dy * dy + dz * dz) < r + (hf(x, y, z) - 0.5f) * 0.9f && W[IDX(x, y, z)] == AIR) W[IDX(x, y, z)] = ym_rock(x, y, z);
            }
}
static void yeti_mouth(u8 *W, int ex, int ey, int ez) {
    for (int z = ez - YM_DEPTH; z <= ez + 9; z++)
        for (int x = ex - 14; x <= ex + 14; x++) {
            int dx = x - ex, ax = abs(dx), in = ez - z; /* in: iceri dogru derinlik */
            float t = clampf((float)in / YM_DEPTH, 0, 1);
            /* agiz iceri girdikce saga sola kivrilir ve daralir */
            float mid = (vn2(in * 0.17f + 3, 11) - 0.5f) * 3.2f * clampf(in / 5.0f, 0, 1);
            float top = YM_H + 1.5f - 5.0f * t + (vn2(x * 0.31f + 17, z * 0.31f + 29) - 0.5f) * 3.0f;
            for (int y = ey - 3; y < WY - 2; y++) {
                int d = y - ey;
                u8 *b = &W[IDX(x, y, z)];
                if (d < 0) { if (*b == AIR) *b = STONE; continue; } /* duz zemin */
                /* asinmis kaya agzi: tabani genis, ustu yuvarlak, kenarlari duzensiz */
                float wd = 6.4f - 2.4f * t + (vn2(d * 0.45f + (dx < mid ? 3.0f : 41.0f), in * 0.25f + 7) - 0.5f) * 3.4f;
                float u = fabsf(dx - mid) / wd, v = d / top;
                float q = powf(u, 1.3f) + powf(fmaxf(v, 0), 1.35f) /* sivri, ucgene yakin kemer */ + (vn3(x * 0.55f, y * 0.55f, z * 0.55f) - 0.5f) * 0.7f;
                int open = q < 1.0f || (ax <= 2 && d <= 3); /* orta gecit her zaman acik */
                if (in >= -4 && open) { *b = AIR; continue; }
                if (in < 0) { /* cephe: iki olcekli gurultu ile basamakli, cikintili kaya */
                    float bulge = vn2(x * 0.17f + 5, d * 0.21f + 9) * 6.0f + vn2(x * 0.5f + 31, d * 0.5f + 13) * 2.2f - 2.2f
                                  + (ax > 6 ? 1.0f : 0) - d * 0.2f - (ax > 9 ? (ax - 9) * 0.8f : 0);
                    *b = (-in <= bulge && d < 17.0f - abs(dx - 2) * 1.2f) ? ym_rock(x, y, z) : AIR;
                } else {
                    float edge = 11.0f + vn2(d * 0.3f, z * 0.3f) * 5.0f, high = 20.0f - abs(dx - 2) * 1.15f + (vn2(x * 0.35f, z * 0.35f) - 0.5f) * 5.0f;
                    if (*b != AIR && ax < edge && d < high) {
                        /* agzin cevresi: derine gittikce artan kara kaya lekeleri (keskin kenar yok) */
                        int dark = q < 2.0f && vn3(x * 0.3f + 9, y * 0.3f, z * 0.3f) > 0.72f - 0.45f * t;
                        *b = dark ? DARKROCK : ym_rock(x, y, z);
                    } else if (*b == AIR && in <= 2 && d < high) *b = ym_rock(x, y, z); /* cephede delik kalmasin */
                }
            }
        }
    for (int z = ez - 10; z <= ez + 2; z++) /* tavandan buz sarkitlari (bas ustu bos kalir) */
        for (int x = ex - 7; x <= ex + 7; x++) {
            if (hf(x, 7, z) > 0.16f) continue;
            int y = ey + 4;
            while (y < ey + YM_H + 2 && W[IDX(x, y, z)] == AIR) y++;
            if (y >= ey + YM_H + 2) continue; /* ustunde tavan yok */
            int len = 1 + (int)(hf(x, 11, z) * 2.99f);
            for (int l = 1; l <= len && y - l >= ey + 4; l++) W[IDX(x, y - l, z)] = ICE;
        }
    for (int z = ez - 11; z <= ez + 3; z++) /* duvar diplerinde kar birikintisi ve buz dikitleri */
        for (int x = ex - 9; x <= ex + 9; x++) {
            if (abs(x - ex) <= 2 || W[IDX(x, ey, z)] != AIR) continue;
            if (W[IDX(x - 1, ey, z)] == AIR && W[IDX(x + 1, ey, z)] == AIR) continue; /* duvara degmiyor */
            float r = hf(x, 13, z);
            if (r < 0.40f) W[IDX(x, ey, z)] = SNOW;
            else if (r < 0.52f) { W[IDX(x, ey, z)] = ICE; if (r < 0.45f && W[IDX(x, ey + 1, z)] == AIR) W[IDX(x, ey + 1, z)] = ICE; }
        }
    /* dipte dagilmis kayalar (kapinin ortasi acik kalir) */
    ym_boulder(W, ex - 7, ey, ez + 3, 2.4f);
    ym_boulder(W, ex - 10, ey, ez + 5, 1.6f);
    ym_boulder(W, ex + 8, ey, ez + 2, 2.1f);
    ym_boulder(W, ex + 6, ey, ez + 6, 1.1f);
    ym_boulder(W, ex - 5, ey, ez + 7, 0.8f);
    for (int z = ez - 5; z <= ez + 11; z++) /* zemin: kar, tas ve kara kaya lekeleri */
        for (int x = ex - 10; x <= ex + 10; x++) {
            float n = vn2(x * 0.27f + 60, z * 0.27f + 20);
            W[IDX(x, ey - 1, z)] = n > 0.62f ? DARKROCK : (n > 0.42f || z < ez ? ROCK : SNOW);
        }
    for (int z = ez - 2; z <= ez + 6; z++) /* cikintilarin ustune kar */
        for (int x = ex - 13; x <= ex + 13; x++)
            for (int y = ey + 2; y < ey + 16 && y < WY - 2; y++)
                if (W[IDX(x, y, z)] == AIR && (W[IDX(x, y - 1, z)] == ROCK || W[IDX(x, y - 1, z)] == DARKROCK) && hf(x, y, z) < 0.55f)
                    W[IDX(x, y - 1, z)] = SNOW;
}

static void mtn_gen(void) {
    static short H[WX * WZ]; static float Hs[WX];
    u8 *W = worlds[4];
    memset(W, 0, NW); mtn_nch = 0;
    for (int i = 0; i < MAXCHEST; i++) if (chests[i].used && chests[i].dim == 5) chests[i].used = 0; /* eski surumden kalan dag bolgesi sandiklari */
    for (int x = 0; x < WX; x++) { /* yeryuzunun kuzey kenari yuksekligi: kesisme cizgisinde ayni yukseklikten baslanir */
        int t = 44;
        for (int y = WY - 1; y > 0; y--) { u8 b = worlds[0][IDX(x, y, 0)]; if (b != AIR && !is_water(b) && b != LEAVES) { t = y; break; } }
        Hs[x] = (float)t;
    }
    for (int z = 0; z < WZ; z++) /* yukseklik haritasi */
        for (int x = 0; x < WX; x++) {
            float j = (float)(WZ - MT_OV - z); /* kesisme seridinin kuzeyindeki uzaklik */
            float gx = x * 31.0f / (WX - 1), gz = z * 31.0f / (WZ - 1);
            int ix = (int)gx, iz = (int)gz, jx = ix < 31 ? ix + 1 : 31, jz = iz < 31 ? iz + 1 : 31;
            float fx = gx - ix, fz = gz - iz;
            float m = lerp(lerp(MTN_MAP[iz * 32 + ix], MTN_MAP[iz * 32 + jx], fx), lerp(MTN_MAP[jz * 32 + ix], MTN_MAP[jz * 32 + jx], fx), fz);
            m += (fbm2(x * 0.06f + 811, z * 0.06f + 523) - 0.5f) * 8.0f + (vn2(x * 0.11f + 44, z * 0.11f + 91) - 0.5f) * 3.0f; /* kayalik puruzler */
            static const short PK[5][2] = {{56, 98}, {112, 14}, {170, 36}, {160, 164}, {12, 112}};
            for (int k = 0; k < 5; k++) { /* bulutlari delen sivri zirveler */
                float dx = (float)(x - PK[k][0]), dz = (float)(z - PK[k][1]);
                m = fmaxf(m, WY - 3 - sqrtf(dx * dx + dz * dz) * 1.25f + (vn2(x * 0.15f + 7, z * 0.15f + 3) - 0.5f) * 5.0f);
            }
            { /* magara kosesi: arkada ucurum, iki yanda kaya kollari, onde duz patika */
                int ax = abs(x - CAVE_X), dz = z - CAVE_Z;
                if (dz <= 0 && dz > -24 && ax < 22) { /* ucgen zirve: tepesi hafif yana kacik, yamaclar kirik; yandaki omuz daha alcak */
                    float tri = 64.0f - abs(x - CAVE_X - 2) * 1.25f, omuz = 57.0f - abs(x - CAVE_X + 10) * 1.5f;
                    m = fmaxf(m, fmaxf(tri, omuz) + (vn2(x * 0.23f + 3, z * 0.23f + 17) - 0.5f) * 6.0f + (vn2(x * 0.61f, z * 0.61f) - 0.5f) * 2.5f - (dz < -6 ? (-6 - dz) * 0.9f : 0));
                }
                if (dz > 0 && dz <= 14 && ax >= 11 && ax < 19) m = fmaxf(m, 55.0f - dz * 0.8f - (ax - 11) * 0.6f);
                if (dz > 0 && dz <= 26 && ax < 11) m = 41.0f;
            }
            float s = sm(clampf(j / 30.0f, 0, 1)), h = lerp(Hs[x], m, s);
            if (h > WY - 3) h = WY - 3;
            if (h < 14) h = 14;
            H[x + WX * z] = (short)h;
        }
    for (int z = 0; z < WZ; z++) /* bloklar: vadide cim ve donmus goller, yukarida kaya, kar ve buzul */
        for (int x = 0; x < WX; x++) {
            int h = H[x + WX * z], sl = 0;
            static const int DX[4] = {1, -1, 0, 0}, DZ[4] = {0, 0, 1, -1};
            for (int k = 0; k < 4; k++) {
                int nx = x + DX[k], nz = z + DZ[k];
                if (nx < 0 || nz < 0 || nx >= WX || nz >= WZ) continue;
                int d = abs(H[nx + WX * nz] - h); if (d > sl) sl = d;
            }
            int snowline = 46 + (int)(vn2(x * 0.05f + 9, z * 0.05f + 3) * 5.0f);
            float gl = vn2(x * 0.035f + 200, z * 0.035f + 400);
            u8 top = STONE, sub = STONE; int topn = 1;
            if (h >= snowline) {
                if (sl >= 4) { top = STONE; sub = STONE; topn = 1; }
                else if (gl > 0.60f) { top = ICE; sub = ICE; topn = 5; }        /* buzul */
                else { top = SNOW; sub = STONE; topn = 2; }                    /* kar */
            } else if (h >= 40) {
                if (sl < 3 && vn2(x * 0.12f + 5, z * 0.12f + 8) > 0.55f) { top = SNOW; sub = STONE; topn = 2; } /* kar lekeleri */
            }
            W[IDX(x, 0, z)] = BEDROCK;
            for (int y = 1; y <= h; y++) {
                u8 b = STONE;
                if (y > h - topn) b = (y == h) ? top : sub;
                else if (y >= 2) {
                    float r = hf(x, y, z);
                    if (r < 0.011f) b = COAL; else if (r < 0.017f) b = IRON; else if (y < 38 && r < 0.0205f) b = GOLD; else if (y < 26 && r < 0.0218f) b = DIAMOND;
                }
                W[IDX(x, y, z)] = b;
            }
        }
    /* ---- buz magarasi: yamactan girilen kivrimli, asagi inen tunel; sonunda dagin icinde sarkitli buz salonu ---- */
    int hx = 96, hz = 96, bestm = -1;
    for (int tr = 0; tr < 600; tr++) { /* salon yeri: altinda ve cevresinde kalin dag kutlesi olan nokta */
        int x0 = 34 + (int)(rnd() % (unsigned)(WX - 68)), z0 = 44 + (int)(rnd() % (unsigned)(WZ - 92)), mn = 99;
        for (int dz = -12; dz <= 12; dz += 6) for (int dx = -12; dx <= 12; dx += 6) { int h = H[(x0 + dx) + WX * (z0 + dz)]; if (h < mn) mn = h; }
        if (mn > bestm) { bestm = mn; hx = x0; hz = z0; }
        if (mn >= 50) { hx = x0; hz = z0; break; }
    }
    const int ex = CAVE_X, ez = CAVE_Z, ey = 42; /* giris: guneybati kosesindeki kaya girintisi */
    const float hallY = 37.0f;
    int steps = (int)(sqrtf((float)((hx - ex) * (hx - ex) + (hz - ez) * (hz - ez))) / 1.4f) + 1;
    float sx = (float)ex, sz = (float)(ez - YM_DEPTH + 1), sy = ey + 2.0f, px = sx, py = sy, pz = sz, cy = sy;
    for (int i = 0; i <= steps; i++) {
        float u = (float)i / steps, ease = u * u * (3 - 2 * u), wig = sinf(u * 7.0f) * 5.0f * sinf(u * PI);
        float dx = hx - sx, dz = hz - sz, dd = sqrtf(dx * dx + dz * dz) + 0.001f;
        px = sx + dx * u - dz / dd * wig; pz = sz + dz * u + dx / dd * wig;
        int ix = (int)clampf(px, 4, WX - 5), iz = (int)clampf(pz, 4, WZ - 5);
        float tgt = lerp(sy, hallY, ease);
        if (u > 0.08f && H[ix + WX * iz] - 4.0f < tgt) tgt = H[ix + WX * iz] - 4.0f; /* kayanin icinde kal */
        if (tgt < 10) tgt = 10;
        cy += clampf(tgt - cy, -0.5f, 0.5f); /* yukseklik adim adim degisir: tunel kopmaz */
        py = cy;
        mtn_carve(W, px, py, pz, 2.4f + vn2(i * 0.3f + 50, 7) * 0.9f);
    }
    for (float yy = cy; yy > hallY + 0.5f || yy < hallY - 0.5f; yy += (yy > hallY ? -1.0f : 1.0f)) mtn_carve(W, (float)hx, yy, (float)hz, 2.6f); /* salona dikey baglanti */
    yeti_mouth(W, ex, ey, ez);
    px = (float)hx; pz = (float)hz; py = hallY;
    for (int dz = -10; dz <= 10; dz++) /* buz salonu */
        for (int dy = -6; dy <= 6; dy++)
            for (int dx = -10; dx <= 10; dx++) {
                float e = (dx / 9.0f) * (dx / 9.0f) + (dy / 5.0f) * (dy / 5.0f) + (dz / 8.0f) * (dz / 8.0f);
                if (e < 1.0f) mtn_carve(W, px + dx, py + dy, pz + dz, 0.75f);
            }
    for (int k = 0; k < 64; k++) { /* salonun zemini buz, sarkit ve dikitler, tavanda parlayan kristaller */
        float fx = (rndf() * 2 - 1) * 8.0f, fz = (rndf() * 2 - 1) * 7.0f;
        int x = (int)(px + fx), z = (int)(pz + fz);
        if ((fx / 9.0f) * (fx / 9.0f) + (fz / 8.0f) * (fz / 8.0f) >= 0.9f || fx * fx + fz * fz < 7.0f * 7.0f * 0.0f + 9.0f) continue; /* merkez (coken zemin) bos kalir */
        int yc = -1, yf = -1;
        for (int y = (int)py; y < (int)py + 8 && y < WY - 2; y++) if (W[IDX(x, y, z)] != AIR) { yc = y; break; }
        for (int y = (int)py; y > (int)py - 8 && y > 3; y--) if (W[IDX(x, y, z)] != AIR) { yf = y; break; }
        if (yc >= 0 && k % 2 == 0) for (int d = 1; d <= 2 + (int)(rnd() % 3u) && W[IDX(x, yc - d, z)] == AIR; d++) W[IDX(x, yc - d, z)] = ICE;       /* sarkit */
        if (yf >= 0 && k % 3 == 0) for (int d = 1; d <= 1 + (int)(rnd() % 3u) && W[IDX(x, yf + d, z)] == AIR; d++) W[IDX(x, yf + d, z)] = ICE;       /* dikit */
        if (yc >= 0 && k % 7 == 1) W[IDX(x, yc, z)] = GLOW; /* parlayan buz kristali */
        if (yf >= 0 && k % 5 == 2) W[IDX(x, yf, z)] = ICE;
    }
    { /* ---- YETI ARENASI: salonun altinda buyuk magara + kuzeyinde duvarla kapali karanli oda ---- */
        int ax = (int)px, az = (int)pz, hy = (int)py;
        for (int y = (int)py + 1; y > (int)py - 8 && y > 3; y--) if (W[IDX(ax, y, az)] != AIR) { hy = y + 1; break; }
        int cc = hy - 7 < 24 ? hy - 7 : 24;
        if (cc < 18) cc = 18;
        for (int dz = -YT_R; dz <= YT_R; dz++) /* kubbe: merkezde yuksek, kenarda alcak tavan */
            for (int dx = -YT_R; dx <= YT_R; dx++) {
                float d = sqrtf((float)(dx * dx + dz * dz)); if (d >= YT_R) continue;
                int x = ax + dx, z = az + dz, top = cc - (int)((d / YT_R) * (d / YT_R) * 8.0f);
                W[IDX(x, YT_FLOORY, z)] = hf(x, 3, z) < 0.45f ? ICE : STONE;
                for (int y = YT_FLOORY + 1; y <= top; y++) W[IDX(x, y, z)] = AIR;
            }
        for (int k = 0; k < 110; k++) { /* tavanda sarkitlar, zeminde dikitler, tavanda parlayan kristaller */
            float a2 = rndf() * 2 * PI, d = rndf() * (YT_R - 2);
            int x = ax + (int)(cosf(a2) * d), z = az + (int)(sinf(a2) * d), top = cc - (int)((d / YT_R) * (d / YT_R) * 8.0f);
            if (z < az - YT_R + 5 && abs(x - ax) < 8) continue; /* karanli odanin onu bos */
            for (int l = 0; l < 2 + (int)(rnd() % 4u); l++) if (W[IDX(x, top - l, z)] == AIR) W[IDX(x, top - l, z)] = ICE;
            if (k % 8 == 3 && W[IDX(x, top + 1, z)] != AIR) W[IDX(x, top + 1, z)] = GLOW;
            if (k % 4 == 1 && d > 9 && W[IDX(x, YT_FLOORY + 1, z)] == AIR) for (int l = 1; l <= 1 + (int)(rnd() % 3u) && W[IDX(x, YT_FLOORY + l, z)] == AIR; l++) W[IDX(x, YT_FLOORY + l, z)] = ICE;
        }
        for (int z = az - YT_R - 10; z <= az - YT_R - 3; z++) /* karanli oda */
            for (int x = ax - 6; x <= ax + 6; x++) { W[IDX(x, YT_FLOORY, z)] = STONE; for (int y = YT_FLOORY + 1; y <= YT_FLOORY + 7; y++) W[IDX(x, y, z)] = AIR; }
        for (int z = az - YT_R - 1; z <= az - YT_R + 1; z++) /* oda ile arena arasi: duvara kadar koridor */
            for (int x = ax - 3; x <= ax + 3; x++) for (int y = YT_FLOORY + 1; y <= YT_FLOORY + 5; y++) W[IDX(x, y, z)] = AIR;
        for (int x = ax - 3; x <= ax + 3; x++) for (int y = YT_FLOORY + 1; y <= YT_FLOORY + 5; y++) W[IDX(x, y, az - YT_R - 2)] = DARKROCK; /* patlayacak duvar */
        W[IDX(1, 0, 0)] = GLOW; /* surum isareti + arena koordinatlari (4 bit sayilar blok kimligi olarak) */
        W[IDX(2, 0, 0)] = (u8)(ax >> 4); W[IDX(3, 0, 0)] = (u8)(ax & 15); W[IDX(4, 0, 0)] = (u8)(az >> 4); W[IDX(5, 0, 0)] = (u8)(az & 15);
        W[IDX(6, 0, 0)] = AIR; W[IDX(7, 0, 0)] = (u8)(hy >> 4); W[IDX(8, 0, 0)] = (u8)(hy & 15);
    }
    mtn_mouths(W, H, (int)px, (int)pz);
    W[IDX(0, 0, 0)] = BEDROCK; /* "uretildi" isareti */
}
static void mtn_make_chests(void) { /* ilk gecisten hemen sonra, dag bolgesi aktifken (sandik kaydi bu boyuta yazilir) */
    for (int i = 0; i < mtn_nch; i++) gen_chest(mtn_chp[i][0], mtn_chp[i][1], mtn_chp[i][2], 3);
    mtn_nch = 0;
}
static void mtn_populate(void) { /* her giriste yamaclara keciler */
    int placed = 0;
    for (int tries = 0; tries < 900 && placed < 12; tries++) {
        int x = 12 + (int)(rnd() % (unsigned)(WX - 24)), z = 10 + (int)(rnd() % (unsigned)(WZ - 40)), y = topy[x + WX * z];
        u8 b = gb(x, y, z);
        if (y < 36 || !(b == GRASS || b == STONE || b == SNOW || b == GRAVEL) || solid_b(gb(x, y + 1, z)) || solid_b(gb(x, y + 2, z))) continue;
        spawn_mob(MOB_GOAT, x + .5f, y + 1, z + .5f); placed++;
    }
}
static void mtn_sync(int to) { /* ortak MT_OV satirlik seridi iki harita arasinda esitle */
    for (int y = 0; y < WY; y++)
        for (int z = 0; z < MT_OV; z++)
            for (int x = 0; x < WX; x++) {
                int a = IDX(x, y, z), b = IDX(x, y, WZ - MT_OV + z);
                if (to) worlds[4][b] = worlds[0][a]; else worlds[0][a] = worlds[4][b];
            }
}
static void mtn_cross(int to) { /* to = 1: yeryuzunden dag bolgesine, 0: geri */
    fall_land_all();
    if (to && (worlds[4][0] != BEDROCK || worlds[4][IDX(1, 0, 0)] != GLOW)) mtn_gen(); /* arenasiz eski surum de yeniden uretilir */
    mtn_sync(to);
    mtn = to; set_dim(0);
    pl.z += to ? (float)(WZ - MT_OV) : -(float)(WZ - MT_OV);
    reset_entities();
    if (to) { mtn_make_chests(); mtn_populate(); }
    rebuild_all(); sim_rescan();
    fade_in = 0.45f;
    sayw(to ? "DAG BOLGESI" : "YERYUZU");
}
static void mtn_update(void) { /* sinira yaklasinca haritanin devamina gec (yalnizca kuzey, dag tarafi) */
    if (cur_dim != 0 || state != ST_PLAY) return;
    if (!mtn && pl.z < 1.5f) mtn_cross(1);
    else if (mtn && pl.z > WZ - MT_OV + 3.0f) mtn_cross(0);
}

/* ---- REQIEM: cift numarali yerler gizli oda + sandik, tek numaralilar ham damar ---- */
static void req_site(int i, int *x, int *y, int *z) {
    static const int P[6][2] = {{24, 26}, {168, 48}, {48, 168}, {144, 144}, {26, 96}, {166, 118}};
    *x = P[i][0] + (int)((seed >> i) % 9) - 4; *z = P[i][1] + (int)((seed >> (i + 4)) % 9) - 4; *y = SEA - 5 + (i % 3);
}
static void req_build(void) {
    for (int i = 0; i < 6; i++) {
        int x, y, z; req_site(i, &x, &y, &z);
        if (!(i & 1)) {
            for (int dy = -1; dy <= 4; dy++) for (int dz = -3; dz <= 3; dz++) for (int dx = -3; dx <= 3; dx++) /* once kabuk */
                sb(x + dx, y + dy, z + dz, (dy == 4 || dy == -1 || abs(dx) == 3 || abs(dz) == 3) ? SBRICK : SANDSTONE);
            for (int dy = 0; dy <= 3; dy++) for (int dz = -2; dz <= 2; dz++) for (int dx = -2; dx <= 2; dx++) sb(x + dx, y + dy, z + dz, AIR);
            sb(x - 2, y + 2, z, GLOW); sb(x + 2, y + 2, z, GLOW);
            Chest *c = chest_new(x, y, z);
            if (c) { memset(c->s, 0, sizeof(c->s)); sb(x, y, z, CHEST); loot_put(c, REQIEM, 3 + rnd() % 3); }
        } else
            for (int dy = 0; dy <= 1; dy++) for (int dz = -1; dz <= 1; dz++) for (int dx = -1; dx <= 1; dx++)
                if (dx * dx + dz * dz + dy < 3) sb(x + dx, y + dy, z + dz, REQORE);
    }
    world[IDX(2, 0, 0)] = CRYOBS;
}
static void map_hud(void) {
    int id = inv[hot].id;
    if (id < TMAP || id > TMAP_LAST) return;
    int px = SCR_W - 112, py = 8;
    rect(px - 2, py - 2, 108, 84, RGBA(110, 75, 40, 235));
    rect(px, py, 104, 80, RGBA(224, 195, 135, 235));
    if (cur_dim != 4) { ptext(px + 8, py + 28, 1, 0xFF203050, "COL DUNYASI"); ptext(px + 8, py + 42, 1, 0xFF203050, "HARITASI"); return; }
    int x, y, z; req_site(id - TMAP, &x, &y, &z);
    float dx = x + 0.5f - pl.x, dz = z + 0.5f - pl.z, d = sqrtf(dx * dx + dz * dz);
    float c = cosf(yaw), sn_ = sinf(yaw), rx = dx * c - dz * sn_, fw = -dx * sn_ - dz * c;
    int cx = px + 52, cy = py + 32;
    if (d > 2.0f) {
        for (int k = 1; k <= 8; k++) rect(cx + (int)(rx / d * k * 3) - 1, cy - (int)(fw / d * k * 3) - 1, k > 6 ? 6 : 3, k > 6 ? 6 : 3, k > 6 ? RGBA(200, 30, 30, 255) : RGBA(90, 60, 30, 255));
    } else for (int k = -8; k <= 8; k++) { rect(cx + k - 1, cy + k - 1, 3, 3, RGBA(200, 30, 30, 255)); rect(cx + k - 1, cy - k - 1, 3, 3, RGBA(200, 30, 30, 255)); }
    char t[32];
    snprintf(t, sizeof(t), "%d M  DERIN %d", (int)d, (int)(pl.y - y) > 0 ? (int)(pl.y - y) : 0);
    ptext(px + 6, py + 64, 1, 0xFF203050, t);
}
static void draw_arrows(void) {
    baton = 1;
    for (int i = 0; i < MAXARROW; i++) {
        Arrow *a = &arrows[i];
        if (!a->on) continue;
        float l = sqrtf(a->vx * a->vx + a->vy * a->vy + a->vz * a->vz) + 0.001f, dx = a->vx / l, dy = a->vy / l, dz = a->vz / l;
        if (a->bone) { /* kemik: iki ucu topuzlu beyaz govde */
            for (int k = 0; k < 5; k++) {
                float d = k * 0.15f, kn = (k == 0 || k == 4) ? 0.1f : 0.05f;
                box(a->x - dx * d, a->y - dy * d, a->z - dz * d, kn, kn, kn, 0, 238, 232, 212);
            }
            continue;
        }
        float sz = a->charged ? 0.16f : 0.045f;
        for (int k = 0; k < 6; k++) {
            float d = k * (a->charged ? 0.3f : 0.13f);
            int tip = k == 0;
            box(a->x - dx * d, a->y - dy * d, a->z - dz * d, tip ? sz * 1.8f : sz, tip ? sz * 1.8f : sz, tip ? sz * 1.8f : sz, 0,
                a->req ? 235 : (tip ? 190 : 150), a->req ? (tip ? 190 : 70) : (tip ? 195 : 105), a->req ? 255 : (tip ? 205 : 60));
        }
        if (a->charged) for (int k = 0; k < 8; k++) {
            float p = k * 0.785f + gt * 18;
            box(a->x - dx * k * 0.25f + cosf(p) * 0.4f, a->y + sinf(p) * 0.4f, a->z - dz * k * 0.25f, 0.07f, 0.07f, 0.07f, 0, 255, 150, 255);
        }
    }
    bat_flush(); baton = 0;
}
/* Kara Seytan eli: avuc + dort pence + bas parmak. s: boyut, (fx,fz): parmaklarin yonu */
static void dp_hand(float x, float y, float z, float s, float yw, float fx, float fz, int down) {
    float rx = -fz, rz = fx;
    box(x, y, z, 0.5f * s, down ? 0.22f * s : 0.4f * s, down ? 0.5f * s : 0.22f * s, yw, 38, 10, 48);
    for (int i = 0; i < 4; i++)
        for (int j = 1; j <= 3; j++) {
            float side = (i - 1.5f) * 0.28f * s, f = (0.35f + j * 0.22f) * s;
            float px = x + rx * side + (down ? fx * f : fx * j * 0.08f * s), pz = z + rz * side + (down ? fz * f : fz * j * 0.08f * s);
            float py = down ? y - j * j * 0.05f * s : y + f;
            float w = (0.12f - j * 0.018f) * s;
            box(px, py, pz, w, w, w, yw, j == 3 ? 200 : 52, j == 3 ? 60 : 14, j == 3 ? 235 : 66);
        }
    box(x + rx * 0.68f * s, y + (down ? -0.1f : 0.15f) * s, z + rz * 0.68f * s, 0.12f * s, 0.14f * s, 0.12f * s, yw, 52, 14, 66);
    box(x, y, z, 0.14f * s, down ? 0.24f * s : 0.14f * s, down ? 0.14f * s : 0.24f * s, yw, 230, 40, 200); /* avuc ici gozu */
}
static void draw_devil_powers(void) {
    float fx = -sinf(yaw), fz = -cosf(yaw), rx = -fz, rz = fx;
    baton = 1;
    if (devil_form && dmode) { /* iki yaninda suzulen eller */
        float bob = sinf(gt * 2.5f) * 0.06f, py = pl.y + eyeH - 0.75f + pitch * 1.3f;
        for (int k = -1; k <= 1; k += 2) {
            if (k > 0 && (dhT >= 0 || dsT >= 0)) continue; /* sag el baska iste */
            dp_hand(pl.x + fx * 1.5f + rx * k * 1.05f, py + bob * k, pl.z + fz * 1.5f + rz * k * 1.05f, 0.35f, yaw, fx, fz, 0);
        }
    }
    if (dhT >= 0) {
        float hx = -sinf(dhYaw), hz = -cosf(dhYaw);
        dp_hand(dhX, dhY, dhZ, 1.4f, dhYaw, hx, hz, 1);
        for (int k = 1; k < 6; k++) box(dhX - dhVX * k * 0.025f, dhY - dhVY * k * 0.025f, dhZ - dhVZ * k * 0.025f, 0.28f - k * 0.04f, 0.28f - k * 0.04f, 0.28f - k * 0.04f, gt * 9, 150, 40, 190);
    }
    if (dsT >= 0) { /* sag el: yerinden kalkar, hedefin ustune gider, vurur, geri doner */
        float rpx = pl.x + fx * 1.5f + rx * 1.05f, rpy = pl.y + eyeH - 0.75f + pitch * 1.3f, rpz = pl.z + fz * 1.5f + rz * 1.05f;
        float x = dsX, y = dsY + 0.6f, z = dsZ, sz = 2.8f;
        if (dsT < 0.4f) {
            float u = sm(clampf(dsT / 0.25f, 0, 1)), f = clampf((dsT - 0.25f) / 0.15f, 0, 1);
            x = lerp(rpx, dsX, u); z = lerp(rpz, dsZ, u); y = lerp(lerp(rpy, dsY + 7.0f, u), dsY + 0.6f, f * f); sz = lerp(0.35f, 2.8f, u);
        } else if (dsT > 0.65f) {
            float u = sm(clampf((dsT - 0.65f) / 0.45f, 0, 1));
            x = lerp(dsX, rpx, u); y = lerp(dsY + 0.6f, rpy, u); z = lerp(dsZ, rpz, u); sz = lerp(2.8f, 0.35f, u);
        }
        dp_hand(x, y, z, sz, yaw, fx, fz, 1);
        if (dsT >= 0.4f) {
            float q = (dsT - 0.4f) / 0.7f, R = 1.0f + q * 4.5f;
            for (int k = 0; k < 24; k++) {
                float a = k * (PI / 12);
                box(dsX + cosf(a) * R, dsY + 0.2f, dsZ + sinf(a) * R, 0.3f, 0.35f * (1 - q) + 0.05f, 0.12f, PI / 2 - a, 190, 50, 220);
            }
        }
    }
    if (mouthT >= 0) { /* agzinda cirpinan av: cignendikce kuculur */
        static const u8 C[5][3] = {{235, 150, 160}, {80, 140, 70}, {170, 60, 40}, {235, 235, 230}, {130, 86, 54}};
        const u8 *c = C[mouthType < 5 ? mouthType : 0];
        float k = mouthT < 1.4f ? 1.0f : clampf(1.0f - (mouthT - 1.4f) / 1.2f, 0.15f, 1), j = sinf(gt * 28) * (mouthT < 1.4f ? 0.05f : 0.015f);
        float mx = pl.x + fx * 0.8f + rx * j, mz = pl.z + fz * 0.8f + rz * j, my = pl.y + eyeH - 0.42f + pitch * 0.7f;
        box(mx, my, mz, 0.2f * k, 0.12f * k, 0.12f * k, yaw, c[0], c[1], c[2]);
        box(mx + rx * 0.26f * k, my + 0.04f + j, mz + rz * 0.26f * k, 0.1f * k, 0.1f * k, 0.1f * k, yaw, c[0], c[1], c[2]);
        for (int t = -3; t <= 3; t++) box(mx + rx * t * 0.08f, my + 0.13f * k, mz + rz * t * 0.08f, 0.018f, 0.05f, 0.018f, yaw, 240, 232, 215); /* disler */
    }
    bat_flush(); baton = 0;
}
static void draw_founder_hud(void) {
    if (cur_dim != 1 || !reborn || fbs.state != FS_FIGHT) return;
    float f = clampf(fbs.hp / FB_HP, 0, 1);
    int w = 220, x = (SCR_W - w) / 2, y = 16;
    ctext(SCR_W / 2, 4, 1, 0xFFFFFFFF, "KURUCU BABA");
    rect(x - 2, y - 2, w + 4, 10, RGBA(0, 0, 0, 200));
    rect(x, y, w, 6, RGBA(40, 40, 46, 255));
    rect(x, y, (int)(w * f), 6, fbs.phase2 ? RGBA(255, 150, 60, 255) : RGBA(215, 215, 225, 255));
    rect(x + w / 2, y - 2, 1, 10, RGBA(255, 255, 255, 120));
}

/* KURUCU BABA kitabi: altin blok (GOLDB) uzerinde SBRICK + meydan fenerleri = kaide isareti. Heykelin yeri bundan bulunur
 * (kayit dosyasinda ek veri gerekmez, kayit yuklenince de calisir). Kaidede kucuk bir kitap cizilir; yakinda ekranda yazi cikar. */
static void draw_founder_book(void) {
    if (!(cur_dim == 1 && reborn)) { fb_on = fb_near = fb_ok = fb_have = 0; return; }
    if (fb_have && (gt - fb_chkT > 0.5f || gt < fb_chkT)) { fb_chkT = gt; if (gb(fb_x, fb_y, fb_z) != GOLDB) fb_have = 0; }
    if (!fb_have && fbs.state != FS_DONE && (gt - fb_scanT > 1.5f || gt < fb_scanT)) {
        fb_scanT = gt;
        for (int z = 6; z < WZ - 6 && !fb_have; z++)
            for (int x = 6; x < WX - 6; x++) {
                int h = topy[x + WX * z];
                if (h < 3 || h > WY - 4) continue;
                for (int y = h; y >= h - 1; y--) {
                    if (world[IDX(x, y, z)] != GOLDB || world[IDX(x, y - 1, z)] != SBRICK || world[IDX(x, y + 1, z)] != AIR) continue;
                    if (world[IDX(x - 4, y, z - 2)] != COBBLE || world[IDX(x - 4, y + 1, z - 2)] != GLOW) continue; /* meydan feneri: baska yapilarla karismasin */
                    fb_x = x; fb_y = y; fb_z = z; fb_have = 1;
                    fbs.cx = x; fbs.cz = z + 5; fbs.g = y - 1; /* heykel kaidenin 5 blok arkasinda, merkezde */
                    break;
                }
            }
    }
    fb_on = fb_have; fb_ok = fb_have && fbs.state == FS_IDLE;
    if (!fb_have) { fb_near = 0; return; }
    if (gt - fb_last > 0.25f || gt < fb_last) {
        fb_last = gt;
        float d = (fb_x + .5f - pl.x) * (fb_x + .5f - pl.x) + (fb_z + .5f - pl.z) * (fb_z + .5f - pl.z);
        fb_near = d < 12.0f && fabsf(pl.y - fb_y) < 4.0f;
    }
    if (fbs.state != FS_IDLE) return; /* savas: kitap modeli cizilmez */
    float x = fb_x + 0.5f, y = fb_y + 1.0f, z = fb_z + 0.5f;
    if (!in_view(x, y + 0.1f, z, 0.6f)) return;
    box(x, y + 0.03f, z, 0.26f, 0.03f, 0.19f, 0.35f, 150, 28, 28);   /* alt kapak */
    box(x, y + 0.105f, z, 0.24f, 0.045f, 0.17f, 0.35f, 236, 228, 200); /* sayfalar */
    box(x, y + 0.18f, z, 0.26f, 0.03f, 0.19f, 0.35f, 168, 34, 34);   /* ust kapak */
    box(x, y + 0.213f, z, 0.15f, 0.006f, 0.035f, 0.35f, 255, 215, 0); /* altin baslik seridi */
}
static void show_loading(void);
/* ================= LAN / AD-HOC COK OYUNCULU =================
 * PSP'ler arasi ad-hoc (WLAN) agi. Herkes ayni "grup"a baglanir, paketler PDP yayini (broadcast) ile gider.
 *  - KUR: dunya tohumu (seed) ile yeni dunya acilir, JOIN isteklerine WELCOME ile cevap verilir (slot 0 = kurucu).
 *  - KATIL: JOIN yayinlanir, WELCOME'dan tohum + mod alinir, ayni dunya yerelde uretilir (uretim tohumdan belirlidir).
 *  - Oyuncu durumu 10 Hz gonderilir (konum, bakis, elindeki esya, boyut). Uzak oyuncular yumusatilarak cizilir.
 *  - Oyuncunun kirdigi / koydugu bloklar yayinlanir (son 0.5 sn tekrar gonderilir: paket kaybina karsi).
 *  - Sonradan katilana kurucu, yeryuzundeki tum blok degisikliklerinin kaydini gonderir.
 * Senkronize OLMAYANLAR: yaratiklar, yere dusen esyalar, sandik icerikleri, diger boyutlar (her oyuncu kendi baskasini gorur). */
#define NET_PORT 0x4D43
#define NET_MAXP 4
#define NET_LOG_MAX 8192
#define NET_GROUP "MINERCRAFT"
enum { NP_JOIN = 1, NP_WELCOME, NP_STATE, NP_BLOCK, NP_EDITS, NP_BYE, NP_READY };
typedef struct __attribute__((packed)) { u16 x; u8 y; u16 z; u8 id; } NetEdit;
typedef struct __attribute__((packed)) { u8 t, slot, dim, hotid, flags; float x, y, z, yaw, dayT; } NPState;
typedef struct __attribute__((packed)) { u8 t, slot, dim, n; NetEdit e[16]; } NPBlock;
typedef struct __attribute__((packed)) { u8 t, slot, mode, mac[6]; u32 seed, nedits; float dayT; } NPWelcome;
typedef struct __attribute__((packed)) { u8 t, target, n; u32 start; NetEdit e[40]; } NPEdits;
typedef struct __attribute__((packed)) { u8 t, slot; } NPSimple;
typedef struct { int on, syncing, sync_pos, sync_pass; u8 mac[6], dim, hotid, flags; float x, y, z, yaw, px, py, pz, pyaw, spd, walk, last; } NetPeer;
static NetPeer net_peer[NET_MAXP];
static int net_host, net_slot, net_pdp = -1, net_applying, net_inited;
static u8 net_mac[6];
static u32 net_seed;
static float net_t, net_age;
static const u8 NET_BCAST[6] = {255, 255, 255, 255, 255, 255};
static NetEdit net_log[NET_LOG_MAX];
static u32 net_nlog;
static NetEdit net_recent[16]; static float net_recent_t[16]; static int net_nrecent; /* tekrar gonderilen son degisiklikler */
static const char *titErr;

static void net_send(const void *d, int len) {
    if (net_pdp >= 0) sceNetAdhocPdpSend(net_pdp, (unsigned char *)NET_BCAST, NET_PORT, (void *)d, len, 0, 1);
}
static int net_recv(u8 *src, void *buf, int cap) {
    unsigned short port = 0;
    int len = cap;
    int r = sceNetAdhocPdpRecv(net_pdp, src, &port, buf, &len, 0, 1);
    return (r >= 0 && len > 0) ? len : 0;
}
static int net_count(void) { int n = 1; for (int i = 0; i < NET_MAXP; i++) if (i != net_slot && net_peer[i].on) n++; return n; }
/* ag yiginini baslatir; 0 = basarili, aksi halde hata kodu (titErr ayarlanir) */
static int net_init_adhoc(void) {
    if (sceWlanGetSwitchState() != 1) { titErr = "WLAN ANAHTARINI AC"; return -1; }
    sceUtilityLoadNetModule(PSP_NET_MODULE_COMMON);
    sceUtilityLoadNetModule(PSP_NET_MODULE_ADHOC);
    if (sceNetInit(128 * 1024, 0x20, 4096, 0x20, 4096) < 0) { titErr = "AG BASLATILAMADI"; return -2; }
    net_inited = 1;
    if (sceNetAdhocInit() < 0) { titErr = "ADHOC BASLATILAMADI"; return -3; }
    struct productStruct prod;
    memset(&prod, 0, sizeof(prod));
    memcpy(prod.product, "MINERCRFT", 9);
    if (sceNetAdhocctlInit(0x2000, 0x20, &prod) < 0) { titErr = "ADHOC KONTROL HATASI"; return -4; }
    if (sceNetAdhocctlConnect(NET_GROUP) < 0) { titErr = "GRUBA BAGLANILAMADI"; return -5; }
    int st = 0;
    for (int i = 0; i < 150 && st != 1; i++) { sceNetAdhocctlGetState(&st); if (st != 1) sceKernelDelayThread(100000); }
    if (st != 1) { titErr = "GRUBA BAGLANILAMADI"; return -6; }
    sceWlanGetEtherAddr(net_mac);
    net_pdp = sceNetAdhocPdpCreate(net_mac, NET_PORT, 0x4000, 0);
    if (net_pdp < 0) { titErr = "SOKET ACILAMADI"; net_pdp = -1; return -7; }
    return 0;
}
static void net_stop(void) {
    if (net_pdp >= 0 && net_on) { NPSimple b = {NP_BYE, (u8)net_slot}; for (int i = 0; i < 3; i++) net_send(&b, sizeof(b)); sceKernelDelayThread(20000); }
    net_on = 0;
    if (net_pdp >= 0) { sceNetAdhocPdpDelete(net_pdp, 0); net_pdp = -1; }
    if (net_inited) {
        sceNetAdhocctlDisconnect(); sceNetAdhocctlTerm(); sceNetAdhocTerm(); sceNetTerm();
        sceUtilityUnloadNetModule(PSP_NET_MODULE_ADHOC); sceUtilityUnloadNetModule(PSP_NET_MODULE_COMMON);
        net_inited = 0;
    }
    memset(net_peer, 0, sizeof(net_peer)); net_host = 0; net_nlog = 0; net_nrecent = 0;
}
static void net_screen(const char *a, const char *b) {
    sceGuStart(GU_DIRECT, list);
    sceGuDisable(GU_TEXTURE_2D);
    sceGuClearColor(RGBA(20, 20, 30, 255));
    sceGuClear(GU_COLOR_BUFFER_BIT);
    sceGuDisable(GU_DEPTH_TEST); sceGuEnable(GU_BLEND);
    logo(SCR_W / 2, 90, 5, 0xFF55FF55);
    ctext(SCR_W / 2, 150, 2, 0xFFFFFFFF, a);
    if (b) ctext(SCR_W / 2, 176, 1, 0xFFAAAAAA, b);
    flush2d();
    sceGuFinish(); sceGuSync(0, 0); sceDisplayWaitVblankStart(); sceGuSwapBuffers();
}
static void net_log_add(int x, int y, int z, u8 id) {
    for (u32 k = net_nlog > 48 ? net_nlog - 48 : 0; k < net_nlog; k++) /* son kayitlarla ayniysa (tekrar gonderim) eklenmez */
        if (net_log[k].x == (u16)x && net_log[k].y == (u8)y && net_log[k].z == (u16)z && net_log[k].id == id) return;
    if (net_nlog < NET_LOG_MAX) { net_log[net_nlog].x = (u16)x; net_log[net_nlog].y = (u8)y; net_log[net_nlog].z = (u16)z; net_log[net_nlog].id = id; net_nlog++; }
}
/* yerel oyuncunun yaptigi blok degisikligi (sb icinden cagrilir) */
static void net_on_block(int x, int y, int z, u8 b) {
    if (!net_on || net_applying) return;
    NPBlock p; memset(&p, 0, sizeof(p));
    p.t = NP_BLOCK; p.slot = (u8)net_slot; p.dim = (u8)cur_dim; p.n = 1;
    p.e[0].x = (u16)x; p.e[0].y = (u8)y; p.e[0].z = (u16)z; p.e[0].id = b;
    net_send(&p, (int)offsetof(NPBlock, e) + (int)sizeof(NetEdit));
    if (net_nrecent < 16) { net_recent[net_nrecent] = p.e[0]; net_recent_t[net_nrecent] = 0; net_nrecent++; }
    if (cur_dim == 0 && !mtn) net_log_add(x, y, z, b);
}
static void net_apply_edit(const NetEdit *e) {
    if (e->x >= WX || e->y >= WY || e->z >= WZ) return;
    net_applying = 1;
    sb(e->x, e->y, e->z, e->id);
    net_applying = 0;
}
static void net_handle(const u8 *src, const u8 *d, int len) {
    switch (d[0]) {
    case NP_JOIN: {
        if (!net_host) break;
        int slot = -1;
        for (int i = 1; i < NET_MAXP; i++) if (net_peer[i].on && !memcmp(net_peer[i].mac, src, 6)) { slot = i; break; }
        if (slot < 0) for (int i = 1; i < NET_MAXP; i++) if (!net_peer[i].on) { slot = i; break; }
        if (slot < 0) break; /* oda dolu */
        if (!net_peer[slot].on) { memset(&net_peer[slot], 0, sizeof(NetPeer)); memcpy(net_peer[slot].mac, src, 6); net_peer[slot].on = 1; net_peer[slot].last = net_age; net_peer[slot].dim = 255; }
        NPWelcome w; memset(&w, 0, sizeof(w));
        w.t = NP_WELCOME; w.slot = (u8)slot; w.mode = (u8)mode; memcpy(w.mac, src, 6); w.seed = net_seed; w.nedits = net_nlog; w.dayT = dayT;
        net_send(&w, sizeof(w));
        break; }
    case NP_READY:
        if (net_host && len >= (int)sizeof(NPSimple) && d[1] < NET_MAXP && d[1] > 0) { NetPeer *p = &net_peer[d[1]]; p->syncing = 1; p->sync_pos = 0; p->sync_pass = 0; p->last = net_age; }
        break;
    case NP_EDITS:
        if (len >= (int)offsetof(NPEdits, e) && d[1] == net_slot) {
            const NPEdits *p = (const NPEdits *)d;
            if (cur_dim == 0) { int n = (len - (int)offsetof(NPEdits, e)) / (int)sizeof(NetEdit); if (n > p->n) n = p->n; if (n > 40) n = 40; for (int i = 0; i < n; i++) net_apply_edit(&p->e[i]); }
        }
        break;
    case NP_STATE:
        if (len >= (int)sizeof(NPState)) {
            const NPState *s = (const NPState *)d;
            if (s->slot >= NET_MAXP || s->slot == net_slot) break;
            NetPeer *p = &net_peer[s->slot];
            if (!p->on) { memset(p, 0, sizeof(NetPeer)); p->on = 1; p->px = s->x; p->py = s->y; p->pz = s->z; p->pyaw = s->yaw; }
            memcpy(p->mac, src, 6);
            p->dim = s->dim; p->hotid = s->hotid; p->flags = s->flags; p->x = s->x; p->y = s->y; p->z = s->z; p->yaw = s->yaw; p->last = net_age;
            if (s->slot == 0 && !net_host && cur_dim == 0 && timeMode == 0) dayT = s->dayT; /* kurucunun saati */
        }
        break;
    case NP_BLOCK:
        if (len >= (int)offsetof(NPBlock, e) + (int)sizeof(NetEdit)) {
            const NPBlock *p = (const NPBlock *)d;
            if (p->slot == net_slot || p->slot >= NET_MAXP) break;
            int n = (len - (int)offsetof(NPBlock, e)) / (int)sizeof(NetEdit);
            if (n > p->n) n = p->n;
            if (n > 16) n = 16;
            for (int i = 0; i < n; i++) {
                if (net_host && p->dim == 0) net_log_add(p->e[i].x, p->e[i].y, p->e[i].z, p->e[i].id); /* kurucu kaydi tutar */
                if (p->dim == cur_dim) net_apply_edit(&p->e[i]);
            }
        }
        break;
    case NP_BYE:
        if (len >= (int)sizeof(NPSimple) && d[1] < NET_MAXP && d[1] != net_slot) { net_peer[d[1]].on = 0; }
        break;
    }
}
static float net_angdiff(float a, float b) { float d = fmodf(a - b + 3.14159265f, 6.2831853f); if (d < 0) d += 6.2831853f; return d - 3.14159265f; }
static void net_update(float dt) {
    if (!net_on) return;
    net_age += dt;
    u8 src[6], buf[512];
    for (int n = 0; n < 48; n++) {
        int len = net_recv(src, buf, sizeof(buf));
        if (!len) break;
        if (!memcmp(src, net_mac, 6)) continue;
        net_handle(src, buf, len);
    }
    /* uzak oyuncularin yumusatilmasi, yuruyus animasyonu, zaman asimi */
    for (int i = 0; i < NET_MAXP; i++) {
        NetPeer *p = &net_peer[i];
        if (!p->on || i == net_slot) continue;
        if (net_age - p->last > (p->dim == 255 ? 40.0f : 8.0f)) { p->on = 0; continue; } /* dunya uretirken (dim 255) daha uzun beklenir */
        float k = clampf(dt * 14.0f, 0, 1), ox = p->px, oz = p->pz;
        p->px += (p->x - p->px) * k; p->py += (p->y - p->py) * k; p->pz += (p->z - p->pz) * k;
        p->pyaw += net_angdiff(p->yaw, p->pyaw) * k;
        float sp = sqrtf((p->px - ox) * (p->px - ox) + (p->pz - oz) * (p->pz - oz)) / (dt > 0.0001f ? dt : 0.0001f);
        p->spd += (clampf(sp, 0, 6) - p->spd) * clampf(dt * 8.0f, 0, 1);
        p->walk += dt * (2.0f + p->spd * 2.2f);
    }
    /* durum paketi: 10 Hz */
    net_t += dt;
    if (net_t >= 0.1f) {
        net_t = 0;
        NPState s; memset(&s, 0, sizeof(s));
        s.t = NP_STATE; s.slot = (u8)net_slot; s.dim = (u8)cur_dim; s.hotid = inv[hot].id; s.flags = (u8)((sneak ? 1 : 0) | (flying ? 2 : 0));
        s.x = pl.x; s.y = pl.y; s.z = pl.z; s.yaw = yaw; s.dayT = dayT;
        net_send(&s, sizeof(s));
        /* son 0.5 sn icindeki blok degisiklikleri tekrar gonderilir */
        for (int i = 0; i < net_nrecent; i++) net_recent_t[i] += 0.1f;
        int keep = 0;
        for (int i = 0; i < net_nrecent; i++) if (net_recent_t[i] < 0.5f) { net_recent[keep] = net_recent[i]; net_recent_t[keep] = net_recent_t[i]; keep++; }
        net_nrecent = keep;
        if (net_nrecent) {
            NPBlock p; memset(&p, 0, sizeof(p));
            p.t = NP_BLOCK; p.slot = (u8)net_slot; p.dim = (u8)cur_dim; p.n = (u8)net_nrecent;
            memcpy(p.e, net_recent, net_nrecent * sizeof(NetEdit));
            net_send(&p, (int)offsetof(NPBlock, e) + net_nrecent * (int)sizeof(NetEdit));
        }
        /* kurucu: yeni katilanlara kayit akisi (2 tur) */
        if (net_host)
            for (int i = 1; i < NET_MAXP; i++) {
                NetPeer *p2 = &net_peer[i];
                if (!p2->on || !p2->syncing) continue;
                NPEdits e; memset(&e, 0, sizeof(e));
                e.t = NP_EDITS; e.target = (u8)i; e.start = (u32)p2->sync_pos;
                int n = 0;
                while (n < 40 && (u32)p2->sync_pos < net_nlog) e.e[n++] = net_log[p2->sync_pos++];
                e.n = (u8)n;
                if (n) net_send(&e, (int)offsetof(NPEdits, e) + n * (int)sizeof(NetEdit));
                if ((u32)p2->sync_pos >= net_nlog) { p2->sync_pos = 0; if (++p2->sync_pass >= 2) p2->syncing = 0; }
            }
    }
}
/* kurucu: yeni dunya + oda. 1 = basarili */
static int net_start_host(void) {
    net_screen("LAN KURULUYOR...", "WLAN ANAHTARI ACIK OLMALI");
    if (net_init_adhoc()) { net_stop(); return 0; }
    net_seed = (u32)time(NULL); mode = 1;
    show_loading();
    new_game(net_seed);
    memset(net_peer, 0, sizeof(net_peer)); net_nlog = 0; net_nrecent = 0; net_age = 0;
    net_host = 1; net_slot = 0; net_on = 1;
    return 1;
}
/* katilimci: odayi bul, tohumu al, ayni dunyayi uret. 1 = basarili */
static int net_start_join(void) {
    net_screen("OYUN ARANIYOR...", "O: IPTAL");
    if (net_init_adhoc()) { net_stop(); return 0; }
    NPWelcome w; int got = 0;
    SceCtrlData pd;
    for (int tries = 0; tries < 40 && !got; tries++) {
        u8 j = NP_JOIN;
        net_send(&j, 1);
        for (int k = 0; k < 10 && !got; k++) {
            u8 src[6], buf[512];
            int len;
            while ((len = net_recv(src, buf, sizeof(buf))) > 0) {
                if (len >= (int)sizeof(NPWelcome) && buf[0] == NP_WELCOME && !memcmp(((NPWelcome *)buf)->mac, net_mac, 6)) { memcpy(&w, buf, sizeof(w)); got = 1; break; }
            }
            sceCtrlPeekBufferPositive(&pd, 1);
            if (pd.Buttons & PSP_CTRL_CIRCLE) { titErr = "IPTAL EDILDI"; net_stop(); return 0; }
            sceKernelDelayThread(50000);
        }
    }
    if (!got) { titErr = "OYUN BULUNAMADI"; net_stop(); return 0; }
    mode = w.mode ? 1 : 0; net_seed = w.seed;
    show_loading();
    new_game(net_seed);
    dayT = w.dayT;
    memset(net_peer, 0, sizeof(net_peer)); net_nrecent = 0; net_age = 0;
    net_slot = w.slot; net_host = 0; net_on = 1;
    NPSimple r = {NP_READY, (u8)net_slot};
    for (int i = 0; i < 3; i++) net_send(&r, sizeof(r)); /* kurucu kayit akisini baslatir */
    return 1;
}
/* uzak oyuncular: insan benzeri model, oyuncu basina farkli gomlek rengi */
static void draw_remotes(void) {
    static const u8 SHIRT[NET_MAXP][3] = {{60, 110, 220}, {220, 70, 70}, {70, 190, 90}, {230, 190, 50}};
    if (!net_on) return;
    for (int i = 0; i < NET_MAXP; i++) {
        NetPeer *p = &net_peer[i];
        if (!p->on || i == net_slot || p->dim != cur_dim || !in_view(p->px, p->py + 1, p->pz, 1.8f)) continue;
        Mob m; memset(&m, 0, sizeof(m));
        m.e.x = p->px; m.e.y = p->py; m.e.z = p->pz; m.yaw = p->pyaw;
        part_k = 1.0f;
        float sw = sinf(p->walk) * clampf(p->spd * 0.35f, 0, 1);
        const u8 *c = SHIRT[i];
        float sn = (p->flags & 1) ? -0.12f : 0;
        part(&m, -0.12f, 0.36f + sn, sw * 0.22f, 0.11f, 0.36f, 0.12f, 52, 56, 130);
        part(&m, 0.12f, 0.36f + sn, -sw * 0.22f, 0.11f, 0.36f, 0.12f, 52, 56, 130);
        part(&m, 0, 1.05f + sn, 0, 0.25f, 0.34f, 0.14f, c[0], c[1], c[2]);
        part(&m, -0.34f, 1.05f + sn, -sw * 0.18f, 0.09f, 0.34f, 0.10f, 224, 172, 128);
        part(&m, 0.34f, 1.05f + sn, sw * 0.18f, 0.09f, 0.34f, 0.10f, 224, 172, 128);
        part(&m, 0, 1.64f + sn, 0, 0.23f, 0.23f, 0.23f, 224, 172, 128);
        part(&m, 0, 1.84f + sn, 0, 0.245f, 0.05f, 0.245f, 74, 48, 28);
        part(&m, -0.09f, 1.66f + sn, 0.235f, 0.04f, 0.03f, 0.01f, 30, 40, 90);
        part(&m, 0.09f, 1.66f + sn, 0.235f, 0.04f, 0.03f, 0.01f, 30, 40, 90);
    }
}

#define VOID_VIEW 120.0f   /* VOID gorus mesafesi (adalar seyrek oldugu icin ucuz) */
static void frame(float dt, float fps) {
    anim_water(gt);
    anim_lava(gt);
    /* gokyuzu */
    u8 dc[3] = {135, 206, 235}, nc[3] = {6, 8, 22};
    u8 sk[3];
    for (int i = 0; i < 3; i++) sk[i] = (u8)lerp(nc[i], dc[i], dayf);
    if (LIGHTW) { sk[0] = 150; sk[1] = 218; sk[2] = 250; } /* aydinlik dunya: daha parlak gokyuzu */
    u32 skyc = RGBA(sk[0], sk[1], sk[2], 255);
    if (headW) skyc = LIGHTW ? RGBA(28, 120, 185, 255) : RGBA(20, 60, 160, 255);
    if (DARKDIM) skyc = cur_dim == 2 ? RGBA(46, 6, 6, 255) : (cur_dim == 3 ? void_sky() : RGBA((int)(30 * boss.light), (int)(9 * boss.light), (int)(5 * boss.light), 255));
    sceGuStart(GU_DIRECT, list);
    sceGuDisable(GU_TEXTURE_2D); setup_tex();
    sceGuDisable(GU_CULL_FACE);
    sceGuDepthMask(GU_FALSE);
    sceGuClearColor(skyc);
    sceGuClearDepth(0);
    sceGuClear(GU_COLOR_BUFFER_BIT | GU_DEPTH_BUFFER_BIT);
    sceGuDisable(GU_DEPTH_TEST); sceGuDisable(GU_FOG);
    sceGuEnable(GU_BLEND);
    float fovy = 70.0f + fovAdd;
    float fogfar = headW ? 18.0f : rdist * CS - 4.0f, fognear = fogfar * 0.55f;
    if (LIGHTW && !headW) fognear = fogfar * 0.72f; /* aydinlik dunya: sis uzakta baslar, deniz ufka kadar net */
    if (DARKDIM) { /* zifiri karanlik: yalnizca yakin cevre secilir; elde parlaktas isik verir */
        int lamp = inv[hot].id == GLOW;
        fogfar = lamp ? 24.0f : 11.0f; fognear = lamp ? 5.0f : 1.5f;
        if (cur_dim == 2) { fogfar = 44.0f; fognear = 14.0f; } /* Zigher: magma isigi ile daha genis gorus */
        if (cur_dim == 3) fogfar = VOID_VIEW; /* VOID: sis yok, yalnizca gorus mesafesi */
        if (cur_dim == 1 && boss.light > 0) { /* boss savasi: arena aydinlanir */
            fogfar = lerp(fogfar, 56.0f, boss.light); fognear = lerp(fognear, 24.0f, boss.light);
        }
    }
    if (!headW && cur_dim == 0 && fogfar > mesh_far) { fogfar = mesh_far; fognear = fogfar * 0.55f; }
    cam_update(fovy, fogfar);
    if (!headW && !DARKDIM) { /* gunes, ay, yildizlar: bakis yonune gore */
        float a = (LIGHTW ? 0.25f : dayT) * 2 * PI; /* aydinlik dunyada gunes hep tepede */
        for (int i = 0; i < 90 && dayf < 0.9f; i++) {
            float th = hf(i, 1, 1) * 2 * PI, el = 0.08f + hf(i, 2, 2) * 1.4f;
            sky_dot(cosf(th) * cosf(el), sinf(el), sinf(th) * cosf(el), 1, RGBA(255, 255, 255, (int)((1 - dayf) * 255)));
        }
        sky_dot(-cosf(a), sinf(a), 0.25f, 15, RGBA(255, 220, 80, 255));
        sky_dot(-cosf(a), sinf(a), 0.25f, 10, RGBA(255, 250, 180, 255));
        sky_dot(cosf(a), -sinf(a), -0.25f, 10, RGBA(225, 230, 240, 255));
    }
    /* VOID: gokyuzunde yildiz yok, karanlik atmosfer */
    flush2d();

    /* 3D */
    sceGuEnable(GU_DEPTH_TEST); sceGuDisable(GU_BLEND);
    sceGuEnable(GU_FOG);
    if (cur_dim == 3) sceGuFog(1000.0f, 2000.0f, skyc); /* VOID: sis hicbir seyi etkilemeyecek kadar uzakta */
    else sceGuFog(fognear, fogfar, skyc);
    sceGumMatrixMode(GU_PROJECTION); sceGumLoadIdentity();
    /* yakin kirpma duzlemi duvara yaklastikca kuculur: kose noktalari bloga giremez (x-ray yok) */
    float clear = eye_clearance(cam.ex, cam.ey, cam.ez);
    float znear = clampf(clear * 0.9f / sqrtf(1 + cam.th * cam.th + cam.tv * cam.tv), 0.05f, 0.3f);
    sceGumPerspective(fovy, 16.0f / 9.0f, znear, 300.0f);
    cur_zn = znear; clip_bytes = 0;
    sceGumMatrixMode(GU_VIEW); sceGumLoadIdentity();
    float shp = 0, shy = 0;
    if (state == ST_PLAY && !cur_dim && !mtn && cave.on && cave.state == 1 && cave.t > 0.9f) { /* kapi acilirken sarsinti */
        float ddx = pl.x - cave.x, ddz = pl.z - cave.z, amp = 0.014f * clampf(1 - sqrtf(ddx * ddx + ddz * ddz) / 24, 0, 1);
        shp = sinf(gt * 47) * amp; shy = sinf(gt * 39) * amp;
    }
    if (cur_dim == 1 && boss.shake > 0) { shp += sinf(gt * 53) * 0.02f * boss.shake; shy += sinf(gt * 47 + 1) * 0.02f * boss.shake; }
    if (fbs.shake > 0) { shp += sinf(gt * 55) * 0.02f * fbs.shake; shy += sinf(gt * 49 + 1) * 0.02f * fbs.shake; }
    if (yt.shk > 0 && mtn && cur_dim == 0) { shp += sinf(gt * 55) * 0.026f * yt.shk; shy += sinf(gt * 49 + 2) * 0.026f * yt.shk; } /* Yeti / coken salon */
    if (sd.shk > 0 && cur_dim == 4) { shp += sinf(gt * 57) * 0.026f * sd.shk; shy += sinf(gt * 51 + 1) * 0.026f * sd.shk; } /* Kum Dinozoru */
    if (fin.shake > 0) { shp += sinf(gt * 61) * 0.024f * fin.shake; shy += sinf(gt * 53 + 2) * 0.024f * fin.shake; } /* final sarsintisi */
    sceGumRotateX(-pitch - shp); sceGumRotateY(-yaw - shy);
    ScePspFVector3 tr = {-pl.x, -(pl.y + eyeH), -pl.z};
    sceGumTranslate(&tr);
    sceGumMatrixMode(GU_MODEL); sceGumLoadIdentity();

    find_visible();
    stream_sections();

    sceGuEnable(GU_TEXTURE_2D);
    draw_terrain();
    sceGuDisable(GU_TEXTURE_2D);
    if (!headW && !DARKDIM) { cam.far = 220.0f; sceGuDisable(GU_FOG); draw_clouds(); sceGuEnable(GU_FOG); cam.far = fogfar; }
    draw_cave();
    draw_fallers();
    draw_mobs();
    draw_remotes();
    draw_founder_book();
    draw_founder();
    dz_draw();
    draw_boss();
    draw_devil();
    draw_eon_world();
    draw_items();
    draw_arrows();
    draw_devil_powers();
    draw_ptnt();
    draw_particles();
    if (state == ST_PLAY) {
        Ray r = cast(5.0f);
        if (r.hit && !is_hidden(gb(r.x, r.y, r.z))) outline(r.x, r.y, r.z);
        if (mode == 1 && brk_p > 0 && brk_x >= 0 && gb(brk_x, brk_y, brk_z) != AIR) { /* kirilma catlaklari */
            float need = break_time(gb(brk_x, brk_y, brk_z));
            int st = need > 0 ? (int)(brk_p / need * 10) : 0;
            if (st > 9) st = 9;
            st = st * 8 / 10;
            sceGuEnable(GU_BLEND); sceGuEnable(GU_TEXTURE_2D);
            box_tile = T_CRACK + st;
            float q[6]; sel_box(gb(brk_x, brk_y, brk_z), q);
            box(brk_x + (q[0] + q[3]) * .5f, brk_y + (q[1] + q[4]) * .5f, brk_z + (q[2] + q[5]) * .5f,
                (q[3] - q[0]) * .5f + .005f, (q[4] - q[1]) * .5f + .005f, (q[5] - q[2]) * .5f + .005f, 0, 255, 255, 255);
            box_tile = -1;
            sceGuDisable(GU_TEXTURE_2D);
        }
    }
    sceGuEnable(GU_BLEND); sceGuDepthMask(GU_TRUE);
    sceGuEnable(GU_TEXTURE_2D);
    draw_water();
    sceGuDisable(GU_TEXTURE_2D);
    sceGuDepthMask(GU_FALSE);

    /* 2D */
    sceGuDisable(GU_DEPTH_TEST); sceGuDisable(GU_FOG);
    if (dayf < 0.95f && !cur_dim) rect(0, 0, SCR_W, SCR_H, RGBA(5, 8, 40, (int)((1 - dayf) * 105)));
    if (cur_dim == 1 && boss.light > 0) rect(0, 0, SCR_W, SCR_H, RGBA(120, 40, 10, (int)(26 * boss.light))); /* sicak arena isigi */
    if (fin.glitch > 0 && fin.stage == 1) /* bozulan portal: ekranda parazit seritleri */
        for (int i = 0; i < 6; i++) {
            u32 hv = hsh(i, (int)(gt * 25.0f), 9);
            rect(0, (int)(hv % SCR_H), SCR_W, 1 + (int)((hv >> 8) % 6), (hv & 1) ? RGBA(255, 40, 80, 70) : RGBA(60, 255, 160, 60));
        }
    flush2d();
    if (state == ST_PLAY) draw_hand();
    if (headW) rect(0, 0, SCR_W, SCR_H, RGBA(20, 60, 160, 90));
    if (headL) rect(0, 0, SCR_W, SCR_H, RGBA(255, 90, 10, 170));
    if (clear < 0.02f) rect(0, 0, SCR_W, SCR_H, RGBA(8, 6, 4, 246)); /* blok icindeyken icerisi gorunmez */
    if (inv_t > 0.25f) rect(0, 0, SCR_W, SCR_H, RGBA(255, 0, 0, 70));
    if (portal_t > 0) rect(0, 0, SCR_W, SCR_H, RGBA(14, 0, 24, (int)(255 * clampf(portal_t / 1.1f, 0, 1))));
    if (zp_t > 0) rect(0, 0, SCR_W, SCR_H, RGBA(130, 30, 190, (int)(230 * clampf(zp_t / 1.5f, 0, 1))));
    if (gold_on) { float g2 = clampf((gold_t - (GOLD_T - 1.6f)) / 1.6f, 0, 1); if (g2 > 0) rect(0, 0, SCR_W, SCR_H, RGBA(255, 225, 110, (int)(255 * g2))); } /* sari isik beyaza dogru dolar */
    if (fin.flash > 0) rect(0, 0, SCR_W, SCR_H, RGBA(255, 255, 255, (int)(255 * clampf(fin.flash, 0, 1)))); /* patlama parlamasi */
    if (state == ST_PLAY) draw_devil_screen();
    if (fade_in > 0) rect(0, 0, SCR_W, SCR_H, RGBA(0, 0, 0, (int)(255 * clampf(fade_in, 0, 1))));
    if (state == ST_PLAY || state == ST_DEAD) { draw_hud(fps); draw_boss_hud(); draw_founder_hud(); draw_sd_hud(); draw_yt_hud(); draw_devil_hud(); draw_eon_hud(); }
    if (state == ST_MENU) draw_menu();
    else if (state == ST_INV) draw_inv();
    else if (state == ST_CRAFT) draw_craft();
    else if (state == ST_CHEST) draw_chest();
    else if (state == ST_SLEEP) { /* kararip aydinlanan ekran */
        float k = sleepT < 1.5f ? sleepT / 1.5f : 1.0f - (sleepT - 1.5f) / 1.1f;
        rect(0, 0, SCR_W, SCR_H, RGBA(0, 0, 12, (int)(255 * clampf(k, 0, 1))));
        ctext(SCR_W / 2, 126, 3, 0xFFFFFFFF, "UYUYORSUN...");
    }
    else if (state == ST_HELP) draw_help();
    else if (state == ST_END) draw_end();
    else if (state == ST_DEAD) {
        rect(0, 0, SCR_W, SCR_H, RGBA(120, 0, 0, 160));
        ctext(SCR_W / 2, 100, 4, 0xFFFFFFFF, "OLDUN!");
        ctext(SCR_W / 2, 150, 2, 0xFFFFFFFF, "X: YENIDEN DOGUN");
    }
    flush2d();
    sceGuFinish();
    sceGuSync(0, 0);
    sceDisplayWaitVblankStart();
    sceGuSwapBuffers();
}

static void show_loading(void) {
    sceGuStart(GU_DIRECT, list);
    sceGuDisable(GU_TEXTURE_2D);
    sceGuClearColor(RGBA(20, 20, 30, 255));
    sceGuClear(GU_COLOR_BUFFER_BIT);
    sceGuDisable(GU_DEPTH_TEST); sceGuEnable(GU_BLEND);
    logo(SCR_W / 2, 108, 5, 0xFF55FF55);
    ctext(SCR_W / 2, 160, 2, 0xFFFFFFFF, "DUNYA HAZIRLANIYOR...");
    flush2d();
    sceGuFinish(); sceGuSync(0, 0); sceDisplayWaitVblankStart(); sceGuSwapBuffers();
}

static void menu_action(void) {
    switch (menuSel) {
    case MN_RESUME: state = ST_PLAY; break;
    case MN_MODE: set_mode(!mode); break;
    case MN_TIME: timeMode = (timeMode + 1) % 3; break;
    case MN_AUTOJUMP: autoJump = !autoJump; break;
    case MN_INFO: showInfo = !showInfo; break;
    case MN_SOUND: sndVol = (sndVol + 1) % 6; break;
    case MN_HELP: state = ST_HELP; break;
    case MN_SAVE:
        if (fin.stage == 2 || eon.phase >= 1 || gold_on) { say("SIMDI KAYDEDILEMEZ!"); state = ST_PLAY; break; } /* dunya cokerken kayit alinmaz */
        say(save_world() ? "DUNYA KAYDEDILDI" : "KAYIT BASARISIZ"); state = ST_PLAY; break;
    case MN_LOAD: if (net_on) net_stop(); show_loading(); sayw(load_world() ? "DUNYA YUKLENDI" : "KAYIT YUKLENEMEDI"); state = ST_PLAY; break;
    case MN_NEW: if (net_on) net_stop(); show_loading(); new_game((u32)time(NULL)); state = ST_PLAY; sayw("YENI DUNYA"); break;
    case MN_QUIT: sceKernelExitGame(); break;
    }
}

static void title_frame(void) {
    static const char *TN[6] = {"HAYATTA KALMA", "YARATICI MOD", "KAYITLI DUNYAYI YUKLE", "LAN: OYUN KUR", "LAN: OYUNA KATIL", "CIKIS"};
    static const u8 DECO[6] = {GRASS, TOOL(0, 3), TNT, WORKBENCH, TOOL(3, 3), CACTUS};
    sceGuStart(GU_DIRECT, list);
    sceGuDisable(GU_TEXTURE_2D); setup_tex();
    sceGuDisable(GU_CULL_FACE);
    sceGuClearColor(RGBA(120, 185, 235, 255));
    sceGuClearDepth(0);
    sceGuClear(GU_COLOR_BUFFER_BIT | GU_DEPTH_BUFFER_BIT);
    sceGuDisable(GU_DEPTH_TEST); sceGuDisable(GU_FOG); sceGuEnable(GU_BLEND);
    rect(0, 120, SCR_W, 86, RGBA(170, 215, 245, 255));
    for (int i = 0; i < 15; i++) {
        tspr(i * 32, 206, 32, 32, T_GRASS_S, 0xFFFFFFFF);
        tspr(i * 32, 238, 32, 32, ((i * 7 + 3) % 5 == 0) ? T_COAL : (((i * 5 + 1) % 7 == 0) ? T_IRON : T_DIRT), 0xFFFFFFFF);
    }
    for (int i = 0; i < 4; i++) tspr(22 + i * 142, 174, 32, 32, (i & 1) ? T_ROSE : T_TALLGRASS, 0xFFFFFFFF);
    for (int i = 0; i < 6; i++) {
        int left = i < 3, row = i % 3;
        int y = 22 + row * 52 + (int)(sinf(gt * 2.0f + i) * 4);
        icon(left ? 28 + (row & 1) * 18 : SCR_W - 76 - (row & 1) * 18, y, 48, DECO[i]);
    }
    logo(SCR_W / 2, 32, 5, 0xFF55DDFF);
    ctext(SCR_W / 2, 72, 2, 0xFFFFFFFF, "PSP SURUMU");
    rect(110, 92, 260, 112, RGBA(0, 0, 0, 125));
    for (int i = 0; i < 6; i++) {
        int y = 98 + i * 17;
        if (i == titSel) rect(120, y - 3, 240, 15, RGBA(255, 255, 255, 70));
        ctext(SCR_W / 2, y, 2, i == titSel ? 0xFF55FFFF : 0xFFFFFFFF, TN[i]);
    }
    if (titMsg == 1) ctext(SCR_W / 2, 208, 1, 0xFF3333CC, "KAYIT YUKLENEMEDI");
    else if (titMsg == 2 && titErr) ctext(SCR_W / 2, 208, 1, 0xFF3333CC, titErr);
    ctext(SCR_W / 2, SCR_H - 10, 1, 0xFFFFFFFF, "D-PAD: SEC   X: ONAY");
    flush2d();
    sceGuFinish(); sceGuSync(0, 0); sceDisplayWaitVblankStart(); sceGuSwapBuffers();
}

static void recipe_input(u32 pr, int station) {
    if (pr & PSP_CTRL_UP) recCur = (recCur + nrl - 1) % nrl;
    if (pr & PSP_CTRL_DOWN) recCur = (recCur + 1) % nrl;
    if (pr & PSP_CTRL_CROSS) craft(&REC[rlist[recCur]], station);
    if (pr & PSP_CTRL_CIRCLE) state = ST_PLAY;
}
static void init_palette(void) {
    npal = 0;
    for (int id = 1; id < NB; id++) {
        int hidden = (id > BED && id <= BED_LAST) || (id >= WFLOW && id <= CARROT_LAST) || (id > CHEST && id <= CHEST_LAST) ||
                     (id > DOOR && id <= DOOR_LAST) || (id >= STAIRV && id <= STAIRV_LAST) || id == FRAME || is_hidden(id) || id == ALTAR || id == ZPORTAL || id == LAVA || id == SPAWNER;
        if (is_block(id) && !hidden) pal[npal++] = id;
    }
    for (int id = 1; id < NB; id++) if (!is_block(id)) pal[npal++] = id;
}

int main(void) {
    setup_callbacks();
    scePowerSetClockFrequency(333, 333, 166); /* tam hiz */
    init_gu();
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);

    gen_tex();
    init_palette();
    init_audio();
    build_recipes(0);
    state = ST_TITLE; mode = 0;

    SceCtrlData pad; memset(&pad, 0, sizeof(pad));
    u32 prev = 0;
    u64 last = sceKernelGetSystemTimeWide();
    float fpsAcc = 0, fps = 60; int fpsN = 0;
    int selPrev = 0, selCombo = 0; float selHold = 0, lastTap = -9;

    while (1) {
        u64 now = sceKernelGetSystemTimeWide();
        float dt = (now - last) / 1000000.0f;
        last = now;
        fpsAcc += dt; fpsN++;
        if (fpsAcc >= 0.5f) { fps = fpsN / fpsAcc; fpsAcc = 0; fpsN = 0; }
        if (dt > 0.05f) dt = 0.05f;
        if (dt < 0.001f) dt = 0.001f;
        gt += dt;
        net_update(dt);

        sceCtrlPeekBufferPositive(&pad, 1);
        u32 B = pad.Buttons, pr = B & ~prev;
        int selDown = (B & PSP_CTRL_SELECT) != 0;

        /* SELECT: cift tik = menu, basili + kare = at, basili + ucgen = envanter, basili + O = blogu sec */
        if (selDown && !selPrev) { selHold = 0; selCombo = 0; }
        if (selDown) {
            selHold += dt;
            if (pr & PSP_CTRL_SQUARE) { if (state == ST_PLAY) drop_hand(); else if (state == ST_INV && invTab == 1) drop_slot(vis_to_slot(invCur)); selCombo = 1; }
            if ((pr & PSP_CTRL_CIRCLE) && state == ST_PLAY) { pick_block(); selCombo = 1; pr &= ~(u32)PSP_CTRL_CIRCLE; }
            if (pr & PSP_CTRL_TRIANGLE) {
                if (state == ST_PLAY) { state = ST_INV; invHeld = -1; invTab = mode == 0 ? 0 : 1; build_recipes(0); recCur = 0; }
                else if (state == ST_INV || state == ST_CRAFT || state == ST_CHEST) state = ST_PLAY;
                selCombo = 1;
            }
        }
        if (!selDown && selPrev && !selCombo && selHold < 0.35f) {
            if (gt - lastTap < 0.4f) {
                if (state == ST_PLAY || state == ST_INV || state == ST_CRAFT || state == ST_CHEST) { state = ST_MENU; menuSel = 0; }
                else if (state == ST_MENU || state == ST_HELP) state = ST_PLAY;
                lastTap = -9;
            } else lastTap = gt;
        }
        selPrev = selDown;
        if (selDown) pr &= ~(PSP_CTRL_SQUARE | PSP_CTRL_TRIANGLE);

        if (state != ST_PLAY) { useLock = 1; hint = NULL; } /* menuden donunce basili L blok koymasin */
        if (state != ST_PLAY && state != ST_SLEEP &&
            (pr & (PSP_CTRL_UP | PSP_CTRL_DOWN | PSP_CTRL_LEFT | PSP_CTRL_RIGHT | PSP_CTRL_CROSS))) snd(SN_CLICK, 0.5f, 1.0f);
        if (msgT > 0) msgT -= dt;
        if (nameT > 0) nameT -= dt;

        switch (state) {
        case ST_PLAY:
            update_time(dt);
            net_edit_hook = net_on;
            update_player(dt, &pad, pr);
            net_edit_hook = 0;
            update_mobs(dt);
            boss_update(dt);
            founder_update(dt);
            sd_update(dt);
            mtn_update();
            yt_update(dt);
            dz_update(dt);
            vl_update(dt);
            update_items(dt);
            ranged_update(dt);
            devil_powers_update(dt);
            update_fire(dt); update_ptnt(dt); update_particles(dt);
            sim_update(dt);
            update_zportal(dt);
            update_cave(dt); /* boyut degistirebildigi icin en sonda */
            finale_update(dt); /* portal cekirdekleri, dunyanin yikilisi, VOID ve Kara Seytan */
            break;
        case ST_TITLE:
            if (pr & PSP_CTRL_UP) titSel = (titSel + 5) % 6;
            if (pr & PSP_CTRL_DOWN) titSel = (titSel + 1) % 6;
            if (pr & PSP_CTRL_CROSS) {
                titMsg = 0;
                if (titSel <= 1) {
                    mode = titSel == 0 ? 1 : 0;
                    show_loading(); new_game((u32)time(NULL)); state = ST_PLAY;
                    sayw(mode ? "HAYATTA KAL: AGAC KIR!" : "YARATICI MOD");
                } else if (titSel == 2) {
                    show_loading();
                    if (load_world()) { state = ST_PLAY; sayw("DUNYA YUKLENDI"); } else titMsg = 1;
                } else if (titSel == 3) {
                    if (net_start_host()) { state = ST_PLAY; sayw("LAN: OYUN KURULDU"); } else titMsg = 2;
                } else if (titSel == 4) {
                    if (net_start_join()) { state = ST_PLAY; sayw("LAN: OYUNA KATILDIN"); } else titMsg = 2;
                } else sceKernelExitGame();
            }
            break;
        case ST_MENU:
            if (pr & PSP_CTRL_UP) menuSel = (menuSel + MN_COUNT - 1) % MN_COUNT;
            if (pr & PSP_CTRL_DOWN) menuSel = (menuSel + 1) % MN_COUNT;
            if (pr & (PSP_CTRL_LEFT | PSP_CTRL_RIGHT)) {
                int d = (pr & PSP_CTRL_RIGHT) ? 1 : -1;
                if (menuSel == MN_MODE) set_mode(!mode);
                else if (menuSel == MN_TIME) timeMode = (timeMode + 3 + d) % 3;
                else if (menuSel == MN_DIST) { rdist += d; if (rdist < 2) rdist = 2; if (rdist > 7) rdist = 7; }
                else if (menuSel == MN_LOOK) { lookSens += d; if (lookSens < 1) lookSens = 1; if (lookSens > 5) lookSens = 5; }
                else if (menuSel == MN_AUTOJUMP) autoJump = !autoJump;
                else if (menuSel == MN_INFO) showInfo = !showInfo;
                else if (menuSel == MN_SOUND) { sndVol += d; if (sndVol < 0) sndVol = 0; if (sndVol > 5) sndVol = 5; }
            }
            if (pr & PSP_CTRL_CROSS) menu_action();
            if (pr & PSP_CTRL_CIRCLE) state = ST_PLAY;
            break;
        case ST_HELP:
            if (pr & (PSP_CTRL_CROSS | PSP_CTRL_CIRCLE | PSP_CTRL_START)) state = ST_MENU;
            break;
        case ST_DEAD:
            if (pr & PSP_CTRL_CROSS) respawn();
            break;
        case ST_END: /* Kara Seytan oldun: O = menu, art arda X = ekrani kir */
            end_t += dt;
            if (crackShk > 0) crackShk -= dt * 4;
            if (shatterT >= 0) { /* parcalar dusuyor */
                shatterT += dt;
                if (shatterT > 2.2f) { shatterT = -1; state = ST_PLAY; dmode = 1; useLock = 1; }
            } else if (end_t > 6.0f && (pr & PSP_CTRL_CIRCLE) && !crackN) { if (net_on) net_stop(); state = ST_TITLE; titMsg = 0; }
            else if (end_t > 6.0f && (pr & PSP_CTRL_CROSS)) {
                crackN++; crackShk = 1.0f;
                snd(SN_HIT, 1.0f, 0.5f + crackN * 0.04f);
                if (crackN >= CRACK_N) {
                    void_death = 1; respawn(); /* arkada yeryuzu hazirlanir */
                    state = ST_END; shatterT = 0; devil_form = 1;
                    snd(SN_BOOM, 1.0f, 1.3f); snd(SN_ROAR, 0.8f, 0.6f);
                }
            }
            break;
        case ST_INV:
            if (pr & (PSP_CTRL_LTRIGGER | PSP_CTRL_RTRIGGER)) invTab = !invTab;
            if (invTab == 1) {
                int r = invCur / 9, c = invCur % 9;
                if (pr & PSP_CTRL_UP) r = (r + 3) % 4;
                if (pr & PSP_CTRL_DOWN) r = (r + 1) % 4;
                if (pr & PSP_CTRL_LEFT) c = (c + 8) % 9;
                if (pr & PSP_CTRL_RIGHT) c = (c + 1) % 9;
                invCur = r * 9 + c;
                if (pr & PSP_CTRL_CROSS) inv_pick(vis_to_slot(invCur));
                if ((pr & PSP_CTRL_SQUARE) && invHeld < 0) inv_split(vis_to_slot(invCur));
                if (pr & PSP_CTRL_CIRCLE) { if (invHeld >= 0) invHeld = -1; else state = ST_PLAY; }
            } else if (mode == 0) {
                if (pr & PSP_CTRL_LEFT) palCur = (palCur + npal - 1) % npal;
                if (pr & PSP_CTRL_RIGHT) palCur = (palCur + 1) % npal;
                if (pr & PSP_CTRL_UP) palCur = palCur >= PAL_COLS ? palCur - PAL_COLS : palCur;
                if (pr & PSP_CTRL_DOWN) palCur = palCur + PAL_COLS < npal ? palCur + PAL_COLS : npal - 1;
                if (pr & PSP_CTRL_CROSS) { u8 id = pal[palCur]; inv[hot].id = id; inv[hot].n = maxs(id); inv[hot].d = 0; }
                if (pr & PSP_CTRL_SQUARE) hot = (hot + 8) % 9;   /* KARE: alttaki barda sola */
                if (pr & PSP_CTRL_TRIANGLE) hot = (hot + 1) % 9; /* UCGEN: alttaki barda saga */
                if (pr & PSP_CTRL_CIRCLE) state = ST_PLAY;
            } else {
                recipe_input(pr, 0);
            }
            break;
        case ST_CRAFT:
            recipe_input(pr, craftSt);
            break;
        case ST_CHEST: {
            int r = chest_cur / 9, c = chest_cur % 9;
            if (pr & PSP_CTRL_UP) r = (r + 6) % 7;
            if (pr & PSP_CTRL_DOWN) r = (r + 1) % 7;
            if (pr & PSP_CTRL_LEFT) c = (c + 8) % 9;
            if (pr & PSP_CTRL_RIGHT) c = (c + 1) % 9;
            chest_cur = r * 9 + c;
            if (pr & PSP_CTRL_CROSS) chest_move(0);
            if (pr & PSP_CTRL_SQUARE) chest_move(1);
            if (pr & PSP_CTRL_CIRCLE) { state = ST_PLAY; snd(SN_CHEST, 0.6f, 0.8f); }
            break; }
        case ST_SLEEP:
            update_sleep(dt);
            break;
        }
        prev = B;
        if (state == ST_TITLE) title_frame(); else frame(dt, fps);
    }
    return 0;
}
