#include "common.h"

void func_0001234C(void);
void func_00015808(void);
void func_00014C00(void);
void func_0001A628(void);
void func_000164DC(void);

void func_0001230C(void) {
    func_0001234C();
    func_00015808();
    func_00014C00();
    func_0001A628();
    func_000164DC();
}

INCLUDE_ASM("asm/nonmatchings/main", func_0001234C);

INCLUDE_ASM("asm/nonmatchings/main", func_0001271C);

INCLUDE_ASM("asm/nonmatchings/main", func_00012918);

INCLUDE_ASM("asm/nonmatchings/main", func_000139C8);

INCLUDE_ASM("asm/nonmatchings/main", func_00013BE0);

INCLUDE_ASM("asm/nonmatchings/main", func_00013D5C);

INCLUDE_ASM("asm/nonmatchings/main", func_00013EC8);

INCLUDE_ASM("asm/nonmatchings/main", func_00014C00);

INCLUDE_ASM("asm/nonmatchings/main", func_00014C10);

INCLUDE_ASM("asm/nonmatchings/main", func_00014C90);

INCLUDE_ASM("asm/nonmatchings/main", func_00015190);

INCLUDE_ASM("asm/nonmatchings/main", func_000154F0);

INCLUDE_ASM("asm/nonmatchings/main", func_00015808);

INCLUDE_ASM("asm/nonmatchings/main", func_00015B54);

INCLUDE_ASM("asm/nonmatchings/main", func_000164DC);

INCLUDE_ASM("asm/nonmatchings/main", func_000164F4);

INCLUDE_ASM("asm/nonmatchings/main", func_00016D7C);

INCLUDE_ASM("asm/nonmatchings/main", func_00016DA0);

INCLUDE_ASM("asm/nonmatchings/main", func_00016DB0);

INCLUDE_ASM("asm/nonmatchings/main", func_00016E04);

INCLUDE_ASM("asm/nonmatchings/main", func_000172D8);

INCLUDE_ASM("asm/nonmatchings/main", func_00017AE8);

INCLUDE_ASM("asm/nonmatchings/main", func_00018088);

INCLUDE_ASM("asm/nonmatchings/main", func_00018234);

INCLUDE_ASM("asm/nonmatchings/main", func_00019408);

INCLUDE_ASM("asm/nonmatchings/main", func_00019F10);

INCLUDE_ASM("asm/nonmatchings/main", func_0001A614);

INCLUDE_ASM("asm/nonmatchings/main", func_0001A628);

INCLUDE_ASM("asm/nonmatchings/main", func_0001A640);

INCLUDE_ASM("asm/nonmatchings/main", func_0001B690);

INCLUDE_ASM("asm/nonmatchings/main", func_0001CAC0);

INCLUDE_ASM("asm/nonmatchings/main", func_0001D3A0);

INCLUDE_ASM("asm/nonmatchings/main", func_0001D77C);

INCLUDE_ASM("asm/nonmatchings/main", func_0001D9B4);

INCLUDE_ASM("asm/nonmatchings/main", func_0001DCB8);

INCLUDE_ASM("asm/nonmatchings/main", func_0001DCDC);

INCLUDE_ASM("asm/nonmatchings/main", func_0001DF04);

INCLUDE_ASM("asm/nonmatchings/main", func_0001E1FC);

INCLUDE_ASM("asm/nonmatchings/main", func_0001E4D4);

INCLUDE_ASM("asm/nonmatchings/main", func_0001E728);

INCLUDE_ASM("asm/nonmatchings/main", func_0001E7E4);

INCLUDE_ASM("asm/nonmatchings/main", func_0001E998);

INCLUDE_ASM("asm/nonmatchings/main", func_0001F6D4);

INCLUDE_ASM("asm/nonmatchings/main", func_0001F928);

INCLUDE_ASM("asm/nonmatchings/main", func_000200F4);

INCLUDE_ASM("asm/nonmatchings/main", func_000202E8);

INCLUDE_ASM("asm/nonmatchings/main", func_000203CC);

INCLUDE_ASM("asm/nonmatchings/main", func_00020AC8);

s32 D_000A52B8; /* tentative def -> .comm -> gp-relative via maspsx */
/* accessed via lui/%lo, so larger than 8 bytes (array or struct) */
extern s32 D_000A2E70[];
extern s32 D_000A2E78[];

void func_00020B10(void) {
    D_000A52B8 = 0;
    D_000A2E70[0] = 0x1000;
    D_000A2E78[0] = 0x1000;
}

INCLUDE_ASM("asm/nonmatchings/main", func_00020B30);

INCLUDE_ASM("asm/nonmatchings/main", func_00021038);

INCLUDE_ASM("asm/nonmatchings/main", func_0002108C);

INCLUDE_ASM("asm/nonmatchings/main", func_0002122C);

INCLUDE_RODATA("asm/nonmatchings/main", jtbl_00011014);

INCLUDE_RODATA("asm/nonmatchings/main", jtbl_0001102C);

INCLUDE_RODATA("asm/nonmatchings/main", jtbl_00011044);

INCLUDE_ASM("asm/nonmatchings/main", func_00021378);

INCLUDE_ASM("asm/nonmatchings/main", func_0002224C);

INCLUDE_ASM("asm/nonmatchings/main", func_00022D0C);

INCLUDE_ASM("asm/nonmatchings/main", func_000230B8);

s32 D_000A40EC; /* tentative def -> .comm -> gp-relative via maspsx */
s32 D_000A40F0;
s32 D_000A40F4;
s32 D_000A40F8;
s32 D_000A40FC;

void func_000230C4(s32 arg0, s32 arg1, s32 arg2) {
    D_000A40F0 = arg0;
    D_000A40F4 = arg1;
    D_000A40F8 = arg1;
    D_000A40FC = arg2;
    D_000A40EC = 1;
}

INCLUDE_ASM("asm/nonmatchings/main", func_000230E4);

INCLUDE_ASM("asm/nonmatchings/main", func_00023264);

INCLUDE_ASM("asm/nonmatchings/main", func_00023608);

INCLUDE_ASM("asm/nonmatchings/main", func_000236B0);

INCLUDE_ASM("asm/nonmatchings/main", func_000238A0);

INCLUDE_ASM("asm/nonmatchings/main", func_00023B20);

INCLUDE_ASM("asm/nonmatchings/main", func_00023C3C);

INCLUDE_ASM("asm/nonmatchings/main", func_00023CA4);

INCLUDE_ASM("asm/nonmatchings/main", func_00024084);

INCLUDE_ASM("asm/nonmatchings/main", func_0002429C);

INCLUDE_ASM("asm/nonmatchings/main", func_0002448C);

INCLUDE_ASM("asm/nonmatchings/main", func_000248D8);

INCLUDE_ASM("asm/nonmatchings/main", func_00024CDC);

INCLUDE_ASM("asm/nonmatchings/main", func_00024E10);

INCLUDE_ASM("asm/nonmatchings/main", func_00024FB8);

INCLUDE_ASM("asm/nonmatchings/main", func_00025160);

INCLUDE_ASM("asm/nonmatchings/main", func_0002530C);

INCLUDE_ASM("asm/nonmatchings/main", func_0002591C);

INCLUDE_ASM("asm/nonmatchings/main", func_00025C1C);

INCLUDE_ASM("asm/nonmatchings/main", func_00025C64);

INCLUDE_ASM("asm/nonmatchings/main", func_00025CA8);

INCLUDE_ASM("asm/nonmatchings/main", func_00025F24);

INCLUDE_ASM("asm/nonmatchings/main", func_000261AC);

INCLUDE_ASM("asm/nonmatchings/main", func_00026314);

INCLUDE_ASM("asm/nonmatchings/main", func_000263F8);

INCLUDE_ASM("asm/nonmatchings/main", func_000264AC);

INCLUDE_ASM("asm/nonmatchings/main", func_00026894);

INCLUDE_ASM("asm/nonmatchings/main", func_000271BC);

INCLUDE_ASM("asm/nonmatchings/main", func_000276A8);

INCLUDE_ASM("asm/nonmatchings/main", func_000276B8);

INCLUDE_ASM("asm/nonmatchings/main", func_000277FC);

INCLUDE_ASM("asm/nonmatchings/main", func_00027AA8);

INCLUDE_ASM("asm/nonmatchings/main", func_00028308);

INCLUDE_ASM("asm/nonmatchings/main", func_00028390);

INCLUDE_ASM("asm/nonmatchings/main", func_000283FC);

INCLUDE_ASM("asm/nonmatchings/main", func_000285A4);

INCLUDE_ASM("asm/nonmatchings/main", func_000289A0);

INCLUDE_ASM("asm/nonmatchings/main", func_00029368);

INCLUDE_ASM("asm/nonmatchings/main", func_000293E4);

INCLUDE_ASM("asm/nonmatchings/main", func_000295BC);

INCLUDE_ASM("asm/nonmatchings/main", func_0002963C);

INCLUDE_ASM("asm/nonmatchings/main", func_000297F0);

INCLUDE_ASM("asm/nonmatchings/main", func_00029844);

INCLUDE_ASM("asm/nonmatchings/main", func_000298E0);

INCLUDE_ASM("asm/nonmatchings/main", func_00029920);

INCLUDE_ASM("asm/nonmatchings/main", func_00029CAC);

INCLUDE_ASM("asm/nonmatchings/main", func_0002A00C);

INCLUDE_ASM("asm/nonmatchings/main", func_0002A0C4);

INCLUDE_ASM("asm/nonmatchings/main", func_0002A234);

INCLUDE_ASM("asm/nonmatchings/main", func_0002A3B0);

INCLUDE_ASM("asm/nonmatchings/main", func_0002A518);

INCLUDE_ASM("asm/nonmatchings/main", func_0002A670);

INCLUDE_ASM("asm/nonmatchings/main", func_0002A7D8);

INCLUDE_ASM("asm/nonmatchings/main", func_0002A940);

INCLUDE_ASM("asm/nonmatchings/main", func_0002AA7C);

INCLUDE_ASM("asm/nonmatchings/main", func_0002AC88);

INCLUDE_ASM("asm/nonmatchings/main", func_0002AFBC);

INCLUDE_ASM("asm/nonmatchings/main", func_0002B22C);

INCLUDE_ASM("asm/nonmatchings/main", func_0002B260);

INCLUDE_ASM("asm/nonmatchings/main", func_0002B3DC);

INCLUDE_ASM("asm/nonmatchings/main", func_0002B6FC);

INCLUDE_ASM("asm/nonmatchings/main", func_0002BB34);

INCLUDE_ASM("asm/nonmatchings/main", func_0002BCB4);

INCLUDE_ASM("asm/nonmatchings/main", func_0002BFB4);

INCLUDE_ASM("asm/nonmatchings/main", func_0002C45C);

INCLUDE_ASM("asm/nonmatchings/main", func_0002C720);

INCLUDE_ASM("asm/nonmatchings/main", func_0002C7A8);

INCLUDE_ASM("asm/nonmatchings/main", func_0002C8AC);

INCLUDE_ASM("asm/nonmatchings/main", func_0002C8D8);

INCLUDE_ASM("asm/nonmatchings/main", func_0002C9A8);

INCLUDE_ASM("asm/nonmatchings/main", func_0002C9DC);

INCLUDE_ASM("asm/nonmatchings/main", func_0002CAEC);

INCLUDE_ASM("asm/nonmatchings/main", func_0002CD38);

INCLUDE_ASM("asm/nonmatchings/main", func_0002D2B4);

INCLUDE_ASM("asm/nonmatchings/main", func_0002DB04);

INCLUDE_ASM("asm/nonmatchings/main", func_0002E1EC);

INCLUDE_ASM("asm/nonmatchings/main", func_0002E230);

INCLUDE_ASM("asm/nonmatchings/main", func_0002E2FC);

INCLUDE_ASM("asm/nonmatchings/main", func_0002E3AC);

INCLUDE_ASM("asm/nonmatchings/main", func_0002E410);

INCLUDE_ASM("asm/nonmatchings/main", func_0002E478);

INCLUDE_ASM("asm/nonmatchings/main", func_0002E5F4);

INCLUDE_ASM("asm/nonmatchings/main", func_0002E6F4);

INCLUDE_ASM("asm/nonmatchings/main", func_0002E7CC);

INCLUDE_RODATA("asm/nonmatchings/main", jtbl_0001105C);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011060);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011064);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011068);

INCLUDE_RODATA("asm/nonmatchings/main", jtbl_00011074);

INCLUDE_RODATA("asm/nonmatchings/main", D_0001107C);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011084);

INCLUDE_RODATA("asm/nonmatchings/main", D_0001108C);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011098);

INCLUDE_RODATA("asm/nonmatchings/main", D_000110A0);

INCLUDE_RODATA("asm/nonmatchings/main", D_000110A8);

INCLUDE_RODATA("asm/nonmatchings/main", D_000110B0);

INCLUDE_ASM("asm/nonmatchings/main", func_0002E7F4);

INCLUDE_ASM("asm/nonmatchings/main", func_0002EA10);

INCLUDE_ASM("asm/nonmatchings/main", func_0002EBC0);

INCLUDE_ASM("asm/nonmatchings/main", func_0002EC20);

INCLUDE_ASM("asm/nonmatchings/main", func_0002F9B4);

INCLUDE_ASM("asm/nonmatchings/main", func_0002FAFC);

INCLUDE_ASM("asm/nonmatchings/main", func_0002FB14);

INCLUDE_ASM("asm/nonmatchings/main", func_0002FB30);

INCLUDE_ASM("asm/nonmatchings/main", func_0002FC08);

INCLUDE_ASM("asm/nonmatchings/main", func_0002FC3C);

INCLUDE_ASM("asm/nonmatchings/main", func_0002FE28);

INCLUDE_ASM("asm/nonmatchings/main", func_0002FED0);

INCLUDE_ASM("asm/nonmatchings/main", func_0002FF34);

INCLUDE_ASM("asm/nonmatchings/main", func_0002FFC4);

INCLUDE_ASM("asm/nonmatchings/main", func_0003003C);

INCLUDE_ASM("asm/nonmatchings/main", func_000300B4);

INCLUDE_ASM("asm/nonmatchings/main", func_00030A60);

INCLUDE_ASM("asm/nonmatchings/main", func_00030E44);

INCLUDE_ASM("asm/nonmatchings/main", func_00031000);

INCLUDE_ASM("asm/nonmatchings/main", func_00031288);

INCLUDE_ASM("asm/nonmatchings/main", func_000313E8);

INCLUDE_ASM("asm/nonmatchings/main", func_00031670);

INCLUDE_ASM("asm/nonmatchings/main", func_0003169C);

INCLUDE_ASM("asm/nonmatchings/main", func_000316E4);

INCLUDE_ASM("asm/nonmatchings/main", func_0003170C);

INCLUDE_ASM("asm/nonmatchings/main", func_000317E8);

INCLUDE_ASM("asm/nonmatchings/main", func_000318C4);

INCLUDE_ASM("asm/nonmatchings/main", func_00032D70);

INCLUDE_ASM("asm/nonmatchings/main", func_00032D7C);

INCLUDE_ASM("asm/nonmatchings/main", func_00032E48);

INCLUDE_ASM("asm/nonmatchings/main", func_00032FBC);

INCLUDE_ASM("asm/nonmatchings/main", func_00033018);

INCLUDE_ASM("asm/nonmatchings/main", func_00033348);

INCLUDE_ASM("asm/nonmatchings/main", func_00033720);

INCLUDE_ASM("asm/nonmatchings/main", func_0003382C);

INCLUDE_ASM("asm/nonmatchings/main", func_000338D4);

INCLUDE_ASM("asm/nonmatchings/main", func_00033D4C);

INCLUDE_ASM("asm/nonmatchings/main", func_00033EB0);

INCLUDE_ASM("asm/nonmatchings/main", func_0003406C);

INCLUDE_ASM("asm/nonmatchings/main", func_0003418C);

INCLUDE_ASM("asm/nonmatchings/main", func_000344B0);

INCLUDE_ASM("asm/nonmatchings/main", func_00034518);

INCLUDE_ASM("asm/nonmatchings/main", func_000346F0);

INCLUDE_ASM("asm/nonmatchings/main", func_00034B78);

INCLUDE_ASM("asm/nonmatchings/main", func_00034EE0);

INCLUDE_ASM("asm/nonmatchings/main", func_00035014);

INCLUDE_ASM("asm/nonmatchings/main", func_000352AC);

INCLUDE_ASM("asm/nonmatchings/main", func_00035DC8);

INCLUDE_ASM("asm/nonmatchings/main", func_00035DDC);

INCLUDE_ASM("asm/nonmatchings/main", func_000362CC);

INCLUDE_ASM("asm/nonmatchings/main", func_00036530);

INCLUDE_ASM("asm/nonmatchings/main", func_00036574);

INCLUDE_ASM("asm/nonmatchings/main", func_00036B40);

INCLUDE_ASM("asm/nonmatchings/main", func_000371B0);

INCLUDE_ASM("asm/nonmatchings/main", func_00037300);

void func_00039A84(void);

void func_00037330(void) {
    func_00039A84();
}

INCLUDE_ASM("asm/nonmatchings/main", func_00037350);

INCLUDE_ASM("asm/nonmatchings/main", func_00037CB4);

INCLUDE_ASM("asm/nonmatchings/main", func_0003826C);

INCLUDE_ASM("asm/nonmatchings/main", func_0003831C);

INCLUDE_ASM("asm/nonmatchings/main", func_000385CC);

INCLUDE_ASM("asm/nonmatchings/main", func_000386F4);

INCLUDE_ASM("asm/nonmatchings/main", func_0003881C);

INCLUDE_ASM("asm/nonmatchings/main", func_0003888C);

INCLUDE_ASM("asm/nonmatchings/main", func_000389FC);

INCLUDE_ASM("asm/nonmatchings/main", func_00038C70);

INCLUDE_ASM("asm/nonmatchings/main", func_00038CEC);

INCLUDE_ASM("asm/nonmatchings/main", func_00039A84);

INCLUDE_ASM("asm/nonmatchings/main", func_0003A744);

INCLUDE_ASM("asm/nonmatchings/main", func_0003A998);

INCLUDE_ASM("asm/nonmatchings/main", func_0003AC0C);

INCLUDE_ASM("asm/nonmatchings/main", func_0003AE10);

INCLUDE_ASM("asm/nonmatchings/main", func_0003B1AC);

INCLUDE_ASM("asm/nonmatchings/main", func_0003BCE4);

INCLUDE_ASM("asm/nonmatchings/main", func_0003BD90);

INCLUDE_ASM("asm/nonmatchings/main", func_0003BDC8);

INCLUDE_ASM("asm/nonmatchings/main", func_0003BDEC);

INCLUDE_ASM("asm/nonmatchings/main", func_0003BE38);

INCLUDE_ASM("asm/nonmatchings/main", func_0003C2E4);

INCLUDE_ASM("asm/nonmatchings/main", func_0003D758);

INCLUDE_ASM("asm/nonmatchings/main", func_0003D8B8);

INCLUDE_ASM("asm/nonmatchings/main", func_0003DA18);

INCLUDE_ASM("asm/nonmatchings/main", func_0003DA64);

INCLUDE_ASM("asm/nonmatchings/main", func_0003DB64);

INCLUDE_ASM("asm/nonmatchings/main", func_0003DBE0);

INCLUDE_ASM("asm/nonmatchings/main", func_0003DCE0);

INCLUDE_ASM("asm/nonmatchings/main", func_0003DD5C);

void func_0003DE64(void) {
}

INCLUDE_ASM("asm/nonmatchings/main", func_0003DE6C);

INCLUDE_ASM("asm/nonmatchings/main", func_00040178);

INCLUDE_ASM("asm/nonmatchings/main", func_000403EC);

INCLUDE_ASM("asm/nonmatchings/main", func_00040490);

INCLUDE_ASM("asm/nonmatchings/main", func_00040544);

INCLUDE_ASM("asm/nonmatchings/main", func_0004058C);

INCLUDE_ASM("asm/nonmatchings/main", func_000405A0);

INCLUDE_ASM("asm/nonmatchings/main", func_000406E8);

INCLUDE_ASM("asm/nonmatchings/main", func_00040768);

INCLUDE_ASM("asm/nonmatchings/main", main);

INCLUDE_ASM("asm/nonmatchings/main", func_00040EC0);

INCLUDE_ASM("asm/nonmatchings/main", func_00040ED8);

INCLUDE_ASM("asm/nonmatchings/main", func_0004261C);

INCLUDE_ASM("asm/nonmatchings/main", func_00042B38);

INCLUDE_ASM("asm/nonmatchings/main", func_0004300C);

INCLUDE_ASM("asm/nonmatchings/main", func_000431A4);

INCLUDE_ASM("asm/nonmatchings/main", func_000431B8);

INCLUDE_ASM("asm/nonmatchings/main", func_000432A4);

INCLUDE_ASM("asm/nonmatchings/main", func_000432CC);

INCLUDE_ASM("asm/nonmatchings/main", func_00043348);

INCLUDE_ASM("asm/nonmatchings/main", func_00043F04);

INCLUDE_ASM("asm/nonmatchings/main", func_00044E0C);

INCLUDE_ASM("asm/nonmatchings/main", func_00045E54);

INCLUDE_ASM("asm/nonmatchings/main", func_00046160);

INCLUDE_ASM("asm/nonmatchings/main", func_00046370);

INCLUDE_ASM("asm/nonmatchings/main", func_00046678);

INCLUDE_ASM("asm/nonmatchings/main", func_000466E8);

INCLUDE_ASM("asm/nonmatchings/main", func_00046A58);

INCLUDE_ASM("asm/nonmatchings/main", func_00046EC0);

INCLUDE_ASM("asm/nonmatchings/main", func_0004707C);

INCLUDE_ASM("asm/nonmatchings/main", func_000471A8);

INCLUDE_ASM("asm/nonmatchings/main", func_00047274);

INCLUDE_ASM("asm/nonmatchings/main", func_00047360);

INCLUDE_ASM("asm/nonmatchings/main", func_0004754C);

INCLUDE_ASM("asm/nonmatchings/main", func_00047674);

INCLUDE_ASM("asm/nonmatchings/main", func_00047684);

INCLUDE_ASM("asm/nonmatchings/main", func_000476C8);

INCLUDE_ASM("asm/nonmatchings/main", func_000477C8);

INCLUDE_ASM("asm/nonmatchings/main", func_0004794C);

INCLUDE_ASM("asm/nonmatchings/main", func_000479B4);

INCLUDE_ASM("asm/nonmatchings/main", func_00047A68);

INCLUDE_ASM("asm/nonmatchings/main", func_00047B78);

INCLUDE_ASM("asm/nonmatchings/main", func_00047B84);

INCLUDE_ASM("asm/nonmatchings/main", func_00047BB4);

INCLUDE_ASM("asm/nonmatchings/main", func_00047C18);

INCLUDE_ASM("asm/nonmatchings/main", func_00047FA0);

INCLUDE_ASM("asm/nonmatchings/main", func_000482AC);

INCLUDE_ASM("asm/nonmatchings/main", func_00048490);

INCLUDE_ASM("asm/nonmatchings/main", func_000489BC);

INCLUDE_ASM("asm/nonmatchings/main", func_00048A1C);

INCLUDE_ASM("asm/nonmatchings/main", func_00048AC0);

INCLUDE_ASM("asm/nonmatchings/main", func_00048E70);

INCLUDE_ASM("asm/nonmatchings/main", func_00048F88);

INCLUDE_ASM("asm/nonmatchings/main", func_000491A8);

INCLUDE_ASM("asm/nonmatchings/main", func_000496AC);

INCLUDE_ASM("asm/nonmatchings/main", func_00049C24);

INCLUDE_ASM("asm/nonmatchings/main", func_00049ED8);

INCLUDE_ASM("asm/nonmatchings/main", func_0004A228);

INCLUDE_ASM("asm/nonmatchings/main", func_0004A65C);

INCLUDE_ASM("asm/nonmatchings/main", func_0004A72C);

INCLUDE_ASM("asm/nonmatchings/main", func_0004A7E8);

INCLUDE_ASM("asm/nonmatchings/main", func_0004A800);

INCLUDE_ASM("asm/nonmatchings/main", func_0004AC84);

INCLUDE_ASM("asm/nonmatchings/main", func_0004AEF8);

INCLUDE_ASM("asm/nonmatchings/main", func_0004B0C0);

INCLUDE_ASM("asm/nonmatchings/main", func_0004BEC0);

INCLUDE_ASM("asm/nonmatchings/main", func_0004C09C);

INCLUDE_ASM("asm/nonmatchings/main", func_0004D460);

INCLUDE_ASM("asm/nonmatchings/main", func_0004D518);

INCLUDE_ASM("asm/nonmatchings/main", func_0004D8BC);

INCLUDE_ASM("asm/nonmatchings/main", func_0004D974);

INCLUDE_ASM("asm/nonmatchings/main", func_0004DA0C);

INCLUDE_ASM("asm/nonmatchings/main", func_0004DD78);

INCLUDE_ASM("asm/nonmatchings/main", func_0004DE64);

INCLUDE_ASM("asm/nonmatchings/main", func_0004E13C);

INCLUDE_ASM("asm/nonmatchings/main", func_0004E4C0);

INCLUDE_ASM("asm/nonmatchings/main", func_0004E560);

INCLUDE_ASM("asm/nonmatchings/main", func_0004E70C);

INCLUDE_ASM("asm/nonmatchings/main", func_0004E75C);

INCLUDE_ASM("asm/nonmatchings/main", func_0004E814);

INCLUDE_ASM("asm/nonmatchings/main", func_0004EB6C);

INCLUDE_ASM("asm/nonmatchings/main", func_0004EF3C);

INCLUDE_ASM("asm/nonmatchings/main", func_0004F068);

INCLUDE_ASM("asm/nonmatchings/main", func_0004F250);

INCLUDE_ASM("asm/nonmatchings/main", func_0004F310);

INCLUDE_ASM("asm/nonmatchings/main", func_0004F440);

INCLUDE_ASM("asm/nonmatchings/main", func_0004F4E0);

INCLUDE_ASM("asm/nonmatchings/main", func_0004F598);

INCLUDE_ASM("asm/nonmatchings/main", func_0004F638);

INCLUDE_ASM("asm/nonmatchings/main", func_0004F6F8);

INCLUDE_ASM("asm/nonmatchings/main", func_0004F87C);

INCLUDE_ASM("asm/nonmatchings/main", func_0004F8E0);

INCLUDE_ASM("asm/nonmatchings/main", func_0004FC7C);

INCLUDE_ASM("asm/nonmatchings/main", func_0004FD98);

INCLUDE_ASM("asm/nonmatchings/main", func_0004FDF8);

INCLUDE_ASM("asm/nonmatchings/main", func_0004FE00);

INCLUDE_ASM("asm/nonmatchings/main", func_0004FE30);

INCLUDE_ASM("asm/nonmatchings/main", func_0004FE84);

INCLUDE_ASM("asm/nonmatchings/main", func_0004FEB8);

INCLUDE_ASM("asm/nonmatchings/main", func_0004FF04);

INCLUDE_ASM("asm/nonmatchings/main", func_0004FF34);

INCLUDE_ASM("asm/nonmatchings/main", func_00050124);

INCLUDE_ASM("asm/nonmatchings/main", func_00050168);

void func_00050300(void) {
}

void func_00050308(void) {
}

INCLUDE_ASM("asm/nonmatchings/main", func_00050310);

INCLUDE_ASM("asm/nonmatchings/main", func_00050468);

INCLUDE_ASM("asm/nonmatchings/main", func_000504D8);

INCLUDE_ASM("asm/nonmatchings/main", func_0005054C);

INCLUDE_ASM("asm/nonmatchings/main", func_00050790);

INCLUDE_ASM("asm/nonmatchings/main", func_00051964);

INCLUDE_ASM("asm/nonmatchings/main", func_00051AB4);

INCLUDE_ASM("asm/nonmatchings/main", func_00051DD0);

INCLUDE_ASM("asm/nonmatchings/main", func_00051F24);

INCLUDE_ASM("asm/nonmatchings/main", func_00051F70);

INCLUDE_ASM("asm/nonmatchings/main", func_00052004);

INCLUDE_ASM("asm/nonmatchings/main", func_000520C8);

INCLUDE_ASM("asm/nonmatchings/main", func_00052504);

INCLUDE_ASM("asm/nonmatchings/main", func_00052AB8);

INCLUDE_ASM("asm/nonmatchings/main", func_00052ADC);

INCLUDE_ASM("asm/nonmatchings/main", func_00052B30);

INCLUDE_ASM("asm/nonmatchings/main", func_00052C3C);

INCLUDE_ASM("asm/nonmatchings/main", func_00052CF4);

INCLUDE_ASM("asm/nonmatchings/main", func_00052D4C);

INCLUDE_ASM("asm/nonmatchings/main", func_00052D50);

INCLUDE_ASM("asm/nonmatchings/main", func_00052F10);

INCLUDE_ASM("asm/nonmatchings/main", func_00053420);

INCLUDE_ASM("asm/nonmatchings/main", func_000534C8);

INCLUDE_ASM("asm/nonmatchings/main", func_00053540);

INCLUDE_ASM("asm/nonmatchings/main", func_000536FC);

INCLUDE_ASM("asm/nonmatchings/main", func_000537A0);

INCLUDE_ASM("asm/nonmatchings/main", func_0005392C);

INCLUDE_ASM("asm/nonmatchings/main", func_000539F0);

INCLUDE_ASM("asm/nonmatchings/main", func_00053A64);

INCLUDE_ASM("asm/nonmatchings/main", func_00053DF8);

INCLUDE_ASM("asm/nonmatchings/main", func_00055A0C);

INCLUDE_ASM("asm/nonmatchings/main", func_000563C4);

INCLUDE_ASM("asm/nonmatchings/main", func_00056D7C);

INCLUDE_ASM("asm/nonmatchings/main", func_00056F48);

INCLUDE_ASM("asm/nonmatchings/main", func_00057374);

INCLUDE_ASM("asm/nonmatchings/main", func_00057834);

INCLUDE_ASM("asm/nonmatchings/main", func_00057A18);

INCLUDE_ASM("asm/nonmatchings/main", func_00057AFC);

INCLUDE_ASM("asm/nonmatchings/main", func_00057C68);

INCLUDE_ASM("asm/nonmatchings/main", func_000588C0);

INCLUDE_ASM("asm/nonmatchings/main", func_000589D4);

INCLUDE_ASM("asm/nonmatchings/main", func_00058A20);

INCLUDE_ASM("asm/nonmatchings/main", func_00058A90);

INCLUDE_ASM("asm/nonmatchings/main", func_00058B18);

INCLUDE_ASM("asm/nonmatchings/main", func_00058D54);

INCLUDE_ASM("asm/nonmatchings/main", func_00058DA8);

INCLUDE_ASM("asm/nonmatchings/main", func_0005933C);

INCLUDE_ASM("asm/nonmatchings/main", func_00059418);

INCLUDE_ASM("asm/nonmatchings/main", func_000595B0);

INCLUDE_ASM("asm/nonmatchings/main", func_00059B9C);

INCLUDE_ASM("asm/nonmatchings/main", func_00059C34);

INCLUDE_ASM("asm/nonmatchings/main", func_00059DB4);

INCLUDE_ASM("asm/nonmatchings/main", func_00059FA4);

INCLUDE_ASM("asm/nonmatchings/main", func_0005A028);

INCLUDE_ASM("asm/nonmatchings/main", func_0005A054);

INCLUDE_ASM("asm/nonmatchings/main", func_0005A0D0);

INCLUDE_ASM("asm/nonmatchings/main", func_0005A8E4);

INCLUDE_ASM("asm/nonmatchings/main", func_0005A910);

INCLUDE_ASM("asm/nonmatchings/main", func_0005AAB4);

INCLUDE_ASM("asm/nonmatchings/main", func_0005AE94);

INCLUDE_ASM("asm/nonmatchings/main", func_0005AEA4);

INCLUDE_ASM("asm/nonmatchings/main", func_0005AF48);

INCLUDE_ASM("asm/nonmatchings/main", func_0005AF70);

INCLUDE_ASM("asm/nonmatchings/main", func_0005B05C);

void func_0005B148(void) {
}

INCLUDE_ASM("asm/nonmatchings/main", func_0005B150);

INCLUDE_ASM("asm/nonmatchings/main", DecDCTReset);

INCLUDE_ASM("asm/nonmatchings/main", DecDCTGetEnv);

INCLUDE_ASM("asm/nonmatchings/main", DecDCTPutEnv);

INCLUDE_ASM("asm/nonmatchings/main", DecDCTBufSize);

INCLUDE_ASM("asm/nonmatchings/main", DecDCTin);

INCLUDE_ASM("asm/nonmatchings/main", LIBPRESS_OBJ_194);

INCLUDE_ASM("asm/nonmatchings/main", LIBPRESS_OBJ_1C0);

INCLUDE_ASM("asm/nonmatchings/main", DecDCTout);

INCLUDE_ASM("asm/nonmatchings/main", DecDCTinSync);

INCLUDE_ASM("asm/nonmatchings/main", LIBPRESS_OBJ_22C);

INCLUDE_ASM("asm/nonmatchings/main", DecDCToutSync);

INCLUDE_ASM("asm/nonmatchings/main", LIBPRESS_OBJ_268);

INCLUDE_ASM("asm/nonmatchings/main", DecDCTinCallback);

INCLUDE_ASM("asm/nonmatchings/main", DecDCToutCallback);

INCLUDE_ASM("asm/nonmatchings/main", LIBPRESS_OBJ_2C0);

INCLUDE_ASM("asm/nonmatchings/main", LIBPRESS_OBJ_394);

INCLUDE_ASM("asm/nonmatchings/main", LIBPRESS_OBJ_3A0);

INCLUDE_ASM("asm/nonmatchings/main", LIBPRESS_OBJ_3B0);

INCLUDE_ASM("asm/nonmatchings/main", LIBPRESS_OBJ_440);

INCLUDE_ASM("asm/nonmatchings/main", LIBPRESS_OBJ_4CC);

INCLUDE_ASM("asm/nonmatchings/main", LIBPRESS_OBJ_550);

INCLUDE_ASM("asm/nonmatchings/main", LIBPRESS_OBJ_560);

INCLUDE_ASM("asm/nonmatchings/main", LIBPRESS_OBJ_5E4);

INCLUDE_ASM("asm/nonmatchings/main", LIBPRESS_OBJ_5F4);

INCLUDE_ASM("asm/nonmatchings/main", LIBPRESS_OBJ_60C);

INCLUDE_ASM("asm/nonmatchings/main", DecDCTvlcSize2);

INCLUDE_ASM("asm/nonmatchings/main", DecDCTvlc2);

INCLUDE_ASM("asm/nonmatchings/main", DecDCTvlcBuild);

INCLUDE_ASM("asm/nonmatchings/main", BUILD_OBJ_AC);

INCLUDE_ASM("asm/nonmatchings/main", LoadTPage);

INCLUDE_ASM("asm/nonmatchings/main", EXT_OBJ_A8);

INCLUDE_ASM("asm/nonmatchings/main", EXT_OBJ_AC);

INCLUDE_ASM("asm/nonmatchings/main", LoadClut);

INCLUDE_ASM("asm/nonmatchings/main", LoadClut2);

INCLUDE_ASM("asm/nonmatchings/main", SetDefDrawEnv);

INCLUDE_ASM("asm/nonmatchings/main", EXT_OBJ_228);

INCLUDE_ASM("asm/nonmatchings/main", SetDefDispEnv);

INCLUDE_ASM("asm/nonmatchings/main", SetDumpFnt);

INCLUDE_ASM("asm/nonmatchings/main", FntLoad);

INCLUDE_ASM("asm/nonmatchings/main", FntOpen);

INCLUDE_ASM("asm/nonmatchings/main", FONT_OBJ_36C);

INCLUDE_ASM("asm/nonmatchings/main", FntFlush);

INCLUDE_ASM("asm/nonmatchings/main", func_0005C398);

INCLUDE_ASM("asm/nonmatchings/main", FONT_OBJ_52C);

INCLUDE_ASM("asm/nonmatchings/main", FONT_OBJ_558);

INCLUDE_ASM("asm/nonmatchings/main", FONT_OBJ_5BC);

INCLUDE_ASM("asm/nonmatchings/main", FONT_OBJ_5D4);

INCLUDE_ASM("asm/nonmatchings/main", FONT_OBJ_614);

INCLUDE_ASM("asm/nonmatchings/main", FONT_OBJ_684);

INCLUDE_ASM("asm/nonmatchings/main", FntPrint);

INCLUDE_ASM("asm/nonmatchings/main", FONT_OBJ_818);

INCLUDE_ASM("asm/nonmatchings/main", FONT_OBJ_85C);

INCLUDE_ASM("asm/nonmatchings/main", FONT_OBJ_884);

INCLUDE_ASM("asm/nonmatchings/main", FONT_OBJ_8DC);

INCLUDE_ASM("asm/nonmatchings/main", FONT_OBJ_954);

INCLUDE_ASM("asm/nonmatchings/main", FONT_OBJ_974);

INCLUDE_ASM("asm/nonmatchings/main", FONT_OBJ_994);

INCLUDE_ASM("asm/nonmatchings/main", FONT_OBJ_998);

INCLUDE_ASM("asm/nonmatchings/main", FONT_OBJ_A50);

INCLUDE_ASM("asm/nonmatchings/main", GetTimSize);

INCLUDE_ASM("asm/nonmatchings/main", KROM2TIM_OBJ_64);

INCLUDE_ASM("asm/nonmatchings/main", KROM2TIM_OBJ_68);

INCLUDE_ASM("asm/nonmatchings/main", Krom2Tim);

INCLUDE_ASM("asm/nonmatchings/main", KROM2TIM_OBJ_194);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011508);

INCLUDE_RODATA("asm/nonmatchings/main", D_0001155C);

INCLUDE_RODATA("asm/nonmatchings/main", D_0001157C);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011590);

INCLUDE_RODATA("asm/nonmatchings/main", D_000115BC);

INCLUDE_RODATA("asm/nonmatchings/main", D_000115D0);

INCLUDE_RODATA("asm/nonmatchings/main", D_000115EC);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011600);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011614);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011620);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011634);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011638);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011644);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011650);

INCLUDE_RODATA("asm/nonmatchings/main", D_0001165C);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011668);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011674);

INCLUDE_RODATA("asm/nonmatchings/main", D_0001168C);

INCLUDE_RODATA("asm/nonmatchings/main", D_000116A4);

INCLUDE_RODATA("asm/nonmatchings/main", D_000116B8);

INCLUDE_RODATA("asm/nonmatchings/main", D_000116D0);

INCLUDE_RODATA("asm/nonmatchings/main", D_000116EC);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011704);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011738);

INCLUDE_RODATA("asm/nonmatchings/main", jtbl_00011748);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011764);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011788);

INCLUDE_RODATA("asm/nonmatchings/main", D_000117A8);

INCLUDE_RODATA("asm/nonmatchings/main", D_000118F4);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011904);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011920);

INCLUDE_RODATA("asm/nonmatchings/main", D_0001192C);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011948);

INCLUDE_RODATA("asm/nonmatchings/main", D_0001195C);

INCLUDE_RODATA("asm/nonmatchings/main", jtbl_00011968);

INCLUDE_RODATA("asm/nonmatchings/main", D_0001197C);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011984);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011990);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011998);

INCLUDE_RODATA("asm/nonmatchings/main", D_000119A8);

INCLUDE_RODATA("asm/nonmatchings/main", D_000119E4);

INCLUDE_RODATA("asm/nonmatchings/main", D_000119F0);

INCLUDE_RODATA("asm/nonmatchings/main", D_000119FC);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011A08);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011A24);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011A3C);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011A58);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011A78);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011A84);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011A94);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011AC0);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011AC8);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011AF8);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011B1C);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011B3C);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011B50);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011B74);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011B94);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011BB0);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011BB4);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011BB8);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011BD4);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011BF8);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011C10);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011C28);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011C48);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011C68);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011CAC);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011CC8);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011CE8);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011D04);

INCLUDE_RODATA("asm/nonmatchings/main", jtbl_00011D18);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011D38);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011D48);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011D58);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011D6C);

INCLUDE_RODATA("asm/nonmatchings/main", jtbl_00011D88);

INCLUDE_RODATA("asm/nonmatchings/main", jtbl_00011DA8);

INCLUDE_RODATA("asm/nonmatchings/main", jtbl_00011DC8);

INCLUDE_RODATA("asm/nonmatchings/main", jtbl_00011DE8);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011E08);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011E1C);

INCLUDE_RODATA("asm/nonmatchings/main", D_00011E24);

INCLUDE_RODATA("asm/nonmatchings/main", jtbl_00011E38);

INCLUDE_RODATA("asm/nonmatchings/main", D_00012028);

INCLUDE_RODATA("asm/nonmatchings/main", D_0001203C);

INCLUDE_ASM("asm/nonmatchings/main", KROM2TIM_OBJ_1F8);

INCLUDE_ASM("asm/nonmatchings/main", KROM2TIM_OBJ_474);

INCLUDE_ASM("asm/nonmatchings/main", KROM2TIM_OBJ_574);

INCLUDE_ASM("asm/nonmatchings/main", Krom2RawAdd);

INCLUDE_ASM("asm/nonmatchings/main", ResetGraph);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_110);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_160);

INCLUDE_ASM("asm/nonmatchings/main", SetGraphDebug);

INCLUDE_ASM("asm/nonmatchings/main", SetGraphQueue);

INCLUDE_ASM("asm/nonmatchings/main", GetGraphDebug);

INCLUDE_ASM("asm/nonmatchings/main", DrawSyncCallback);

INCLUDE_ASM("asm/nonmatchings/main", SetDispMask);

INCLUDE_ASM("asm/nonmatchings/main", DrawSync);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_3E4);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_4B4);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_4F0);

INCLUDE_ASM("asm/nonmatchings/main", ClearImage);

INCLUDE_ASM("asm/nonmatchings/main", ClearImage2);

INCLUDE_ASM("asm/nonmatchings/main", LoadImage);

INCLUDE_ASM("asm/nonmatchings/main", StoreImage);

INCLUDE_ASM("asm/nonmatchings/main", MoveImage);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_788);

INCLUDE_ASM("asm/nonmatchings/main", ClearOTag);

INCLUDE_ASM("asm/nonmatchings/main", ClearOTagR);

INCLUDE_ASM("asm/nonmatchings/main", DrawPrim);

INCLUDE_ASM("asm/nonmatchings/main", DrawOTag);

INCLUDE_ASM("asm/nonmatchings/main", PutDrawEnv);

INCLUDE_ASM("asm/nonmatchings/main", DrawOTagEnv);

INCLUDE_ASM("asm/nonmatchings/main", GetDrawEnv);

INCLUDE_ASM("asm/nonmatchings/main", PutDispEnv);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_D4C);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_F64);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_FF4);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_100C);

INCLUDE_ASM("asm/nonmatchings/main", GetDispEnv);

INCLUDE_ASM("asm/nonmatchings/main", GetODE);

INCLUDE_ASM("asm/nonmatchings/main", SetTexWindow);

INCLUDE_ASM("asm/nonmatchings/main", SetDrawArea);

INCLUDE_ASM("asm/nonmatchings/main", SetDrawOffset);

INCLUDE_ASM("asm/nonmatchings/main", SetPriority);

INCLUDE_ASM("asm/nonmatchings/main", SetDrawStp);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_1244);

INCLUDE_ASM("asm/nonmatchings/main", SetDrawMode);

INCLUDE_ASM("asm/nonmatchings/main", SetDrawEnv);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_149C);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_15F8);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_16F0);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_170C);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_172C);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_17A8);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_17C4);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_1840);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_185C);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_1878);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_18F0);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_18F8);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_1910);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_19F0);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_1A48);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_1A88);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_1BF8);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_1C20);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_1C88);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_1CC4);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_1E38);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_1E5C);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_1EBC);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_1EF8);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_20BC);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_20DC);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_2100);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_2114);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_2154);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_219C);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_21CC);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_21F0);

INCLUDE_ASM("asm/nonmatchings/main", func_0005F174);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_223C);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_233C);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_23F4);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_2484);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_24A0);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_2700);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_281C);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_2850);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_2870);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_2888);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_297C);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_298C);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_29C0);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_2AF4);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_2B04);

void SYS_OBJ_2B9C(void) {
}

INCLUDE_ASM("asm/nonmatchings/main", LoadImage2);

INCLUDE_ASM("asm/nonmatchings/main", func_0005FB4C);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_2C20);

INCLUDE_ASM("asm/nonmatchings/main", StoreImage2);

INCLUDE_ASM("asm/nonmatchings/main", func_0005FC38);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_2D0C);

INCLUDE_ASM("asm/nonmatchings/main", MoveImage2);

INCLUDE_ASM("asm/nonmatchings/main", func_0005FD2C);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_2E00);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_2EA8);

INCLUDE_ASM("asm/nonmatchings/main", DrawOTag2);

INCLUDE_ASM("asm/nonmatchings/main", func_0005FE7C);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_2F50);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_2FBC);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_2FE4);

INCLUDE_ASM("asm/nonmatchings/main", GPU_cw);

INCLUDE_ASM("asm/nonmatchings/main", Krom2RawAdd2);

INCLUDE_ASM("asm/nonmatchings/main", KTRANS_OBJ_60);

INCLUDE_ASM("asm/nonmatchings/main", KTRANS_OBJ_6C);

INCLUDE_ASM("asm/nonmatchings/main", KTRANS_OBJ_98);

INCLUDE_ASM("asm/nonmatchings/main", kanjitrans);

INCLUDE_ASM("asm/nonmatchings/main", KTRANS_OBJ_F8);

INCLUDE_ASM("asm/nonmatchings/main", KTRANS_OBJ_1B0);

INCLUDE_ASM("asm/nonmatchings/main", KTRANS_OBJ_22C);

INCLUDE_ASM("asm/nonmatchings/main", KTRANS_OBJ_2AC);

INCLUDE_ASM("asm/nonmatchings/main", KTRANS_OBJ_328);

INCLUDE_ASM("asm/nonmatchings/main", KTRANS_OBJ_3AC);

INCLUDE_ASM("asm/nonmatchings/main", KTRANS_OBJ_3D8);

INCLUDE_ASM("asm/nonmatchings/main", KTRANS_OBJ_47C);

INCLUDE_ASM("asm/nonmatchings/main", KTRANS_OBJ_4A8);

INCLUDE_ASM("asm/nonmatchings/main", KTRANS_OBJ_5C4);

INCLUDE_ASM("asm/nonmatchings/main", KTRANS_OBJ_5C8);

INCLUDE_ASM("asm/nonmatchings/main", hankanjitrans);

INCLUDE_ASM("asm/nonmatchings/main", KTRANS_OBJ_6A4);

INCLUDE_ASM("asm/nonmatchings/main", KTRANS_OBJ_6FC);

INCLUDE_ASM("asm/nonmatchings/main", GetTPage);

INCLUDE_ASM("asm/nonmatchings/main", GetClut);

INCLUDE_ASM("asm/nonmatchings/main", AddPrim);

INCLUDE_ASM("asm/nonmatchings/main", func_00060720);

INCLUDE_ASM("asm/nonmatchings/main", func_00060740);

INCLUDE_ASM("asm/nonmatchings/main", func_00060770);

INCLUDE_ASM("asm/nonmatchings/main", func_000607A0);

INCLUDE_ASM("asm/nonmatchings/main", func_000607C0);

INCLUDE_ASM("asm/nonmatchings/main", func_000607E0);

INCLUDE_ASM("asm/nonmatchings/main", func_00060800);

INCLUDE_ASM("asm/nonmatchings/main", func_00060820);

INCLUDE_ASM("asm/nonmatchings/main", SetLineF3);

INCLUDE_ASM("asm/nonmatchings/main", SetDrawTPage);

INCLUDE_ASM("asm/nonmatchings/main", MargePrim);

INCLUDE_ASM("asm/nonmatchings/main", P36_OBJ_30);

INCLUDE_ASM("asm/nonmatchings/main", rsin);

INCLUDE_ASM("asm/nonmatchings/main", GEO_00_OBJ_2C);

INCLUDE_ASM("asm/nonmatchings/main", sin_1);

INCLUDE_ASM("asm/nonmatchings/main", GEO_00_OBJ_C4);

INCLUDE_ASM("asm/nonmatchings/main", rcos);

void GEO_01_OBJ_98(void) {
}

INCLUDE_ASM("asm/nonmatchings/main", MatrixNormal_0);

INCLUDE_ASM("asm/nonmatchings/main", MatrixNormal_1);

INCLUDE_ASM("asm/nonmatchings/main", MatrixNormal_2);

INCLUDE_ASM("asm/nonmatchings/main", func_00060DA0);

INCLUDE_ASM("asm/nonmatchings/main", InitGeom);

INCLUDE_ASM("asm/nonmatchings/main", SquareRoot0);

INCLUDE_ASM("asm/nonmatchings/main", InvSquareRoot);

INCLUDE_ASM("asm/nonmatchings/main", VectorNormalS);

INCLUDE_ASM("asm/nonmatchings/main", VectorNormal);

INCLUDE_ASM("asm/nonmatchings/main", VectorNormalSS);

INCLUDE_ASM("asm/nonmatchings/main", MSC02_OBJ_100);

INCLUDE_ASM("asm/nonmatchings/main", MatrixNormal);

INCLUDE_ASM("asm/nonmatchings/main", MulMatrix0);

INCLUDE_ASM("asm/nonmatchings/main", ApplyMatrixLV);

INCLUDE_ASM("asm/nonmatchings/main", ApplyMatrix);

INCLUDE_ASM("asm/nonmatchings/main", ApplyMatrixSV);

INCLUDE_ASM("asm/nonmatchings/main", SetRotMatrix);

INCLUDE_ASM("asm/nonmatchings/main", SetTransMatrix);

INCLUDE_ASM("asm/nonmatchings/main", SetFarColor);

INCLUDE_ASM("asm/nonmatchings/main", func_00061500);

INCLUDE_ASM("asm/nonmatchings/main", func_00061520);

INCLUDE_ASM("asm/nonmatchings/main", LightColor);

INCLUDE_ASM("asm/nonmatchings/main", DpqColorLight);

INCLUDE_ASM("asm/nonmatchings/main", DpqColor3);

INCLUDE_ASM("asm/nonmatchings/main", Intpl);

INCLUDE_ASM("asm/nonmatchings/main", Square12);

INCLUDE_ASM("asm/nonmatchings/main", Square0);

INCLUDE_ASM("asm/nonmatchings/main", AverageZ3);

INCLUDE_ASM("asm/nonmatchings/main", AverageZ4);

INCLUDE_ASM("asm/nonmatchings/main", OuterProduct12);

INCLUDE_ASM("asm/nonmatchings/main", OuterProduct0);

INCLUDE_ASM("asm/nonmatchings/main", Lzc);

INCLUDE_ASM("asm/nonmatchings/main", RotTransPers);

INCLUDE_ASM("asm/nonmatchings/main", TransposeMatrix);

INCLUDE_ASM("asm/nonmatchings/main", RotMatrix);

INCLUDE_ASM("asm/nonmatchings/main", FGO_01_OBJ_64);

INCLUDE_ASM("asm/nonmatchings/main", FGO_01_OBJ_CC);

INCLUDE_ASM("asm/nonmatchings/main", FGO_01_OBJ_160);

INCLUDE_ASM("asm/nonmatchings/main", RotMatrixZYX);

INCLUDE_ASM("asm/nonmatchings/main", FGO_03_OBJ_64);

INCLUDE_ASM("asm/nonmatchings/main", FGO_03_OBJ_CC);

INCLUDE_ASM("asm/nonmatchings/main", FGO_03_OBJ_160);

INCLUDE_ASM("asm/nonmatchings/main", RotMatrixX);

INCLUDE_ASM("asm/nonmatchings/main", FGO_04_OBJ_64);

INCLUDE_ASM("asm/nonmatchings/main", RotMatrixY);

INCLUDE_ASM("asm/nonmatchings/main", FGO_05_OBJ_64);

INCLUDE_ASM("asm/nonmatchings/main", RotMatrixZ);

INCLUDE_ASM("asm/nonmatchings/main", FGO_06_OBJ_64);

INCLUDE_ASM("asm/nonmatchings/main", RotSMD_FT4);

INCLUDE_ASM("asm/nonmatchings/main", SMD_06_OBJ_1B8);

INCLUDE_ASM("asm/nonmatchings/main", _patch_gte);

INCLUDE_ASM("asm/nonmatchings/main", func_0006248C);

INCLUDE_ASM("asm/nonmatchings/main", PATCHGTE_OBJ_DC);

INCLUDE_ASM("asm/nonmatchings/main", FlushCache);

INCLUDE_ASM("asm/nonmatchings/main", func_000624D0);

INCLUDE_ASM("asm/nonmatchings/main", func_000624E0);

INCLUDE_ASM("asm/nonmatchings/main", StSetRing);

INCLUDE_ASM("asm/nonmatchings/main", CdInit);

INCLUDE_ASM("asm/nonmatchings/main", EVENT_OBJ_74);

INCLUDE_ASM("asm/nonmatchings/main", EVENT_OBJ_84);

INCLUDE_ASM("asm/nonmatchings/main", EVENT_OBJ_AC);

INCLUDE_ASM("asm/nonmatchings/main", EVENT_OBJ_D4);

INCLUDE_ASM("asm/nonmatchings/main", DeliverEvent);

INCLUDE_ASM("asm/nonmatchings/main", CdStatus);

INCLUDE_ASM("asm/nonmatchings/main", CdMode);

INCLUDE_ASM("asm/nonmatchings/main", CdLastCom);

INCLUDE_ASM("asm/nonmatchings/main", CdLastPos);

INCLUDE_ASM("asm/nonmatchings/main", CdReset);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_98);

INCLUDE_ASM("asm/nonmatchings/main", CdFlush);

INCLUDE_ASM("asm/nonmatchings/main", CdSetDebug);

INCLUDE_ASM("asm/nonmatchings/main", CdComstr);

void SYS_OBJ_108(void) {
}

INCLUDE_ASM("asm/nonmatchings/main", CdIntstr);

void SYS_OBJ_13C(void) {
}

INCLUDE_ASM("asm/nonmatchings/main", CdSync);

INCLUDE_ASM("asm/nonmatchings/main", CdReady);

INCLUDE_ASM("asm/nonmatchings/main", CdSyncCallback);

INCLUDE_ASM("asm/nonmatchings/main", CdReadyCallback);

INCLUDE_ASM("asm/nonmatchings/main", CdControl);

INCLUDE_ASM("asm/nonmatchings/main", CdControlF);

INCLUDE_ASM("asm/nonmatchings/main", CdControlB);

INCLUDE_ASM("asm/nonmatchings/main", SYS_OBJ_538);

INCLUDE_ASM("asm/nonmatchings/main", CdMix);

INCLUDE_ASM("asm/nonmatchings/main", CdGetSector);

INCLUDE_ASM("asm/nonmatchings/main", CdGetSector2);

INCLUDE_ASM("asm/nonmatchings/main", CdDataCallback);

INCLUDE_ASM("asm/nonmatchings/main", CdDataSync);

INCLUDE_ASM("asm/nonmatchings/main", CdIntToPos);

INCLUDE_ASM("asm/nonmatchings/main", CdPosToInt);

INCLUDE_ASM("asm/nonmatchings/main", BIOS_OBJ_0);

INCLUDE_ASM("asm/nonmatchings/main", BIOS_OBJ_64);

INCLUDE_ASM("asm/nonmatchings/main", BIOS_OBJ_25C);

INCLUDE_ASM("asm/nonmatchings/main", BIOS_OBJ_35C);

INCLUDE_ASM("asm/nonmatchings/main", BIOS_OBJ_3A8);

INCLUDE_ASM("asm/nonmatchings/main", BIOS_OBJ_428);

INCLUDE_ASM("asm/nonmatchings/main", BIOS_OBJ_4A8);

INCLUDE_ASM("asm/nonmatchings/main", BIOS_OBJ_548);

INCLUDE_ASM("asm/nonmatchings/main", CD_sync);

INCLUDE_ASM("asm/nonmatchings/main", BIOS_OBJ_694);

INCLUDE_ASM("asm/nonmatchings/main", BIOS_OBJ_6C4);

INCLUDE_ASM("asm/nonmatchings/main", BIOS_OBJ_7AC);

INCLUDE_ASM("asm/nonmatchings/main", CD_ready);

INCLUDE_ASM("asm/nonmatchings/main", BIOS_OBJ_914);

INCLUDE_ASM("asm/nonmatchings/main", BIOS_OBJ_944);

INCLUDE_ASM("asm/nonmatchings/main", BIOS_OBJ_A74);

INCLUDE_ASM("asm/nonmatchings/main", CD_cw);

INCLUDE_ASM("asm/nonmatchings/main", BIOS_OBJ_D70);

INCLUDE_ASM("asm/nonmatchings/main", BIOS_OBJ_DA0);

INCLUDE_ASM("asm/nonmatchings/main", BIOS_OBJ_E88);

INCLUDE_ASM("asm/nonmatchings/main", CD_vol);

INCLUDE_ASM("asm/nonmatchings/main", CD_flush);

INCLUDE_ASM("asm/nonmatchings/main", CD_initvol);

INCLUDE_ASM("asm/nonmatchings/main", CD_initintr);

INCLUDE_ASM("asm/nonmatchings/main", CD_init);

INCLUDE_ASM("asm/nonmatchings/main", BIOS_OBJ_1318);

INCLUDE_ASM("asm/nonmatchings/main", CD_datasync);

INCLUDE_ASM("asm/nonmatchings/main", BIOS_OBJ_1440);

INCLUDE_ASM("asm/nonmatchings/main", CD_getsector);

INCLUDE_ASM("asm/nonmatchings/main", CD_getsector2);

INCLUDE_ASM("asm/nonmatchings/main", CD_set_test_parmnum);

INCLUDE_ASM("asm/nonmatchings/main", BIOS_OBJ_1688);

INCLUDE_ASM("asm/nonmatchings/main", BIOS_OBJ_16BC);

INCLUDE_ASM("asm/nonmatchings/main", CdSearchFile);

INCLUDE_ASM("asm/nonmatchings/main", ISO9660_OBJ_108);

INCLUDE_ASM("asm/nonmatchings/main", ISO9660_OBJ_2A4);

INCLUDE_ASM("asm/nonmatchings/main", ISO9660_OBJ_2B0);

INCLUDE_ASM("asm/nonmatchings/main", ISO9660_OBJ_2D8);

INCLUDE_ASM("asm/nonmatchings/main", ISO9660_OBJ_2F8);

INCLUDE_ASM("asm/nonmatchings/main", ISO9660_OBJ_594);

INCLUDE_ASM("asm/nonmatchings/main", ISO9660_OBJ_5BC);

INCLUDE_ASM("asm/nonmatchings/main", ISO9660_OBJ_640);

INCLUDE_ASM("asm/nonmatchings/main", ISO9660_OBJ_660);

INCLUDE_ASM("asm/nonmatchings/main", ISO9660_OBJ_7D4);

INCLUDE_ASM("asm/nonmatchings/main", ISO9660_OBJ_7F0);

INCLUDE_ASM("asm/nonmatchings/main", ISO9660_OBJ_8D4);

INCLUDE_ASM("asm/nonmatchings/main", ISO9660_OBJ_8FC);

INCLUDE_ASM("asm/nonmatchings/main", CDREAD_OBJ_0);

INCLUDE_ASM("asm/nonmatchings/main", CDREAD_OBJ_9C);

INCLUDE_ASM("asm/nonmatchings/main", CDREAD_OBJ_158);

INCLUDE_ASM("asm/nonmatchings/main", CDREAD_OBJ_260);

INCLUDE_ASM("asm/nonmatchings/main", CDREAD_OBJ_32C);

INCLUDE_ASM("asm/nonmatchings/main", CDREAD_OBJ_504);

INCLUDE_ASM("asm/nonmatchings/main", CdReadBreak);

INCLUDE_ASM("asm/nonmatchings/main", CdRead);

INCLUDE_ASM("asm/nonmatchings/main", CDREAD_OBJ_608);

INCLUDE_ASM("asm/nonmatchings/main", CDREAD_OBJ_614);

INCLUDE_ASM("asm/nonmatchings/main", CdReadSync);

INCLUDE_ASM("asm/nonmatchings/main", CDREAD_OBJ_740);

INCLUDE_ASM("asm/nonmatchings/main", CdReadCallback);

INCLUDE_ASM("asm/nonmatchings/main", CdReadMode);

INCLUDE_ASM("asm/nonmatchings/main", CdRead2);

INCLUDE_ASM("asm/nonmatchings/main", CDREAD2_OBJ_4C);

INCLUDE_ASM("asm/nonmatchings/main", CDREAD2_OBJ_84);

INCLUDE_ASM("asm/nonmatchings/main", StClearRing);

INCLUDE_ASM("asm/nonmatchings/main", func_00065750);

INCLUDE_ASM("asm/nonmatchings/main", DsSyncCallback);

INCLUDE_ASM("asm/nonmatchings/main", DsReadyCallback);

INCLUDE_ASM("asm/nonmatchings/main", DsStartCallback);

INCLUDE_ASM("asm/nonmatchings/main", DsDataCallback);

INCLUDE_ASM("asm/nonmatchings/main", data_ready_callback);

INCLUDE_ASM("asm/nonmatchings/main", StGetBackloc);

INCLUDE_ASM("asm/nonmatchings/main", C_004_OBJ_D4);

INCLUDE_ASM("asm/nonmatchings/main", StSetStream);

INCLUDE_ASM("asm/nonmatchings/main", StFreeRing);

INCLUDE_ASM("asm/nonmatchings/main", init_ring_status);

INCLUDE_ASM("asm/nonmatchings/main", StGetNext);

INCLUDE_ASM("asm/nonmatchings/main", func_00065B60);

INCLUDE_ASM("asm/nonmatchings/main", StCdInterrupt);

INCLUDE_ASM("asm/nonmatchings/main", C_011_OBJ_258);

INCLUDE_ASM("asm/nonmatchings/main", C_011_OBJ_3AC);

INCLUDE_ASM("asm/nonmatchings/main", C_011_OBJ_778);

INCLUDE_ASM("asm/nonmatchings/main", C_011_OBJ_814);

INCLUDE_ASM("asm/nonmatchings/main", C_011_OBJ_8B0);

INCLUDE_ASM("asm/nonmatchings/main", C_011_OBJ_90C);

INCLUDE_ASM("asm/nonmatchings/main", C_011_OBJ_91C);

INCLUDE_ASM("asm/nonmatchings/main", C_011_OBJ_948);

INCLUDE_ASM("asm/nonmatchings/main", C_011_OBJ_9C4);

INCLUDE_ASM("asm/nonmatchings/main", C_011_OBJ_A20);

INCLUDE_ASM("asm/nonmatchings/main", VSync);

INCLUDE_ASM("asm/nonmatchings/main", VSYNC_OBJ_A4);

INCLUDE_ASM("asm/nonmatchings/main", VSYNC_OBJ_164);

INCLUDE_ASM("asm/nonmatchings/main", VSYNC_OBJ_178);

INCLUDE_ASM("asm/nonmatchings/main", VSYNC_OBJ_200);

INCLUDE_ASM("asm/nonmatchings/main", ChangeClearPAD);

INCLUDE_ASM("asm/nonmatchings/main", ChangeClearRCnt);

INCLUDE_ASM("asm/nonmatchings/main", ResetCallback);

INCLUDE_ASM("asm/nonmatchings/main", InterruptCallback);

INCLUDE_ASM("asm/nonmatchings/main", DMACallback);

INCLUDE_ASM("asm/nonmatchings/main", VSyncCallback);

INCLUDE_ASM("asm/nonmatchings/main", VSyncCallbacks);

INCLUDE_ASM("asm/nonmatchings/main", StopCallback);

INCLUDE_ASM("asm/nonmatchings/main", RestartCallback);

INCLUDE_ASM("asm/nonmatchings/main", CheckCallback);

INCLUDE_ASM("asm/nonmatchings/main", GetIntrMask);

INCLUDE_ASM("asm/nonmatchings/main", SetIntrMask);

INCLUDE_ASM("asm/nonmatchings/main", INTR_OBJ_194);

INCLUDE_ASM("asm/nonmatchings/main", INTR_OBJ_26C);

INCLUDE_ASM("asm/nonmatchings/main", INTR_OBJ_410);

INCLUDE_ASM("asm/nonmatchings/main", INTR_OBJ_43C);

INCLUDE_ASM("asm/nonmatchings/main", INTR_OBJ_4EC);

INCLUDE_ASM("asm/nonmatchings/main", INTR_OBJ_584);

INCLUDE_ASM("asm/nonmatchings/main", INTR_OBJ_624);

INCLUDE_ASM("asm/nonmatchings/main", INTR_OBJ_68C);

INCLUDE_ASM("asm/nonmatchings/main", INTR_OBJ_69C);

INCLUDE_ASM("asm/nonmatchings/main", func_00066F60);

INCLUDE_ASM("asm/nonmatchings/main", func_00066F68);

INCLUDE_ASM("asm/nonmatchings/main", ReturnFromException);

INCLUDE_ASM("asm/nonmatchings/main", ResetEntryInt);

INCLUDE_ASM("asm/nonmatchings/main", HookEntryInt);

INCLUDE_ASM("asm/nonmatchings/main", startIntrVSync);

INCLUDE_ASM("asm/nonmatchings/main", INTR_VB_OBJ_58);

INCLUDE_ASM("asm/nonmatchings/main", INTR_VB_OBJ_C4);

INCLUDE_ASM("asm/nonmatchings/main", INTR_VB_OBJ_F0);

INCLUDE_ASM("asm/nonmatchings/main", startIntrDMA);

INCLUDE_ASM("asm/nonmatchings/main", INTR_DMA_OBJ_4C);

INCLUDE_ASM("asm/nonmatchings/main", INTR_DMA_OBJ_1CC);

void INTR_DMA_OBJ_270(void) {
}

INCLUDE_ASM("asm/nonmatchings/main", INTR_DMA_OBJ_278);

INCLUDE_ASM("asm/nonmatchings/main", func_00067370);

INCLUDE_ASM("asm/nonmatchings/main", func_00067384);

INCLUDE_ASM("asm/nonmatchings/main", PadChkVsync);

INCLUDE_ASM("asm/nonmatchings/main", PadStartCom);

INCLUDE_ASM("asm/nonmatchings/main", PadStopCom);

INCLUDE_ASM("asm/nonmatchings/main", PadChkMtap);

void PADENTRY_OBJ_A4(void) {
}

INCLUDE_ASM("asm/nonmatchings/main", PadGetState);

INCLUDE_ASM("asm/nonmatchings/main", PADENTRY_OBJ_158);

INCLUDE_ASM("asm/nonmatchings/main", PADENTRY_OBJ_15C);

INCLUDE_ASM("asm/nonmatchings/main", PadInfoMode);

INCLUDE_ASM("asm/nonmatchings/main", PADENTRY_OBJ_250);

INCLUDE_ASM("asm/nonmatchings/main", PadInfoAct);

INCLUDE_ASM("asm/nonmatchings/main", PADENTRY_OBJ_2E4);

INCLUDE_ASM("asm/nonmatchings/main", PADENTRY_OBJ_2F0);

INCLUDE_ASM("asm/nonmatchings/main", PADENTRY_OBJ_2FC);

INCLUDE_ASM("asm/nonmatchings/main", PADENTRY_OBJ_308);

INCLUDE_ASM("asm/nonmatchings/main", PADENTRY_OBJ_314);

INCLUDE_ASM("asm/nonmatchings/main", PADENTRY_OBJ_324);

INCLUDE_ASM("asm/nonmatchings/main", PadInfoComb);

INCLUDE_ASM("asm/nonmatchings/main", PADENTRY_OBJ_3CC);

INCLUDE_ASM("asm/nonmatchings/main", PadSetActAlign);

INCLUDE_ASM("asm/nonmatchings/main", PadSetMainMode);

INCLUDE_ASM("asm/nonmatchings/main", PadSetAct);

INCLUDE_ASM("asm/nonmatchings/main", func_00067850);

INCLUDE_ASM("asm/nonmatchings/main", func_00067968);

INCLUDE_ASM("asm/nonmatchings/main", func_00067994);

INCLUDE_ASM("asm/nonmatchings/main", func_000679FC);

INCLUDE_ASM("asm/nonmatchings/main", func_00067B68);

INCLUDE_ASM("asm/nonmatchings/main", func_00067B7C);

INCLUDE_ASM("asm/nonmatchings/main", func_00067C48);

INCLUDE_ASM("asm/nonmatchings/main", func_00067C8C);

INCLUDE_ASM("asm/nonmatchings/main", func_00067EA0);

INCLUDE_ASM("asm/nonmatchings/main", func_00067F68);

INCLUDE_ASM("asm/nonmatchings/main", func_00068140);

INCLUDE_ASM("asm/nonmatchings/main", func_00068374);

INCLUDE_ASM("asm/nonmatchings/main", func_00068404);

INCLUDE_ASM("asm/nonmatchings/main", SysEnqIntRP);

INCLUDE_ASM("asm/nonmatchings/main", SysDeqIntRP);

INCLUDE_ASM("asm/nonmatchings/main", _padSetAct);

INCLUDE_ASM("asm/nonmatchings/main", _padSetCmd);

INCLUDE_ASM("asm/nonmatchings/main", _padSendAtLoadInfo);

INCLUDE_ASM("asm/nonmatchings/main", PADCMD_OBJ_90);

INCLUDE_ASM("asm/nonmatchings/main", _padRecvAtLoadInfo);

INCLUDE_ASM("asm/nonmatchings/main", PADCMD_OBJ_18C);

INCLUDE_ASM("asm/nonmatchings/main", PADCMD_OBJ_1D8);

INCLUDE_ASM("asm/nonmatchings/main", PADCMD_OBJ_1DC);

INCLUDE_ASM("asm/nonmatchings/main", _padGetActSize);

INCLUDE_ASM("asm/nonmatchings/main", _padLoadActInfo);

INCLUDE_ASM("asm/nonmatchings/main", PADCMD_OBJ_2E4);

INCLUDE_ASM("asm/nonmatchings/main", PADCMD_OBJ_2F8);

INCLUDE_ASM("asm/nonmatchings/main", PADCMD_OBJ_390);

INCLUDE_ASM("asm/nonmatchings/main", PADCMD_OBJ_3A0);

INCLUDE_ASM("asm/nonmatchings/main", PADCMD_OBJ_538);

INCLUDE_ASM("asm/nonmatchings/main", PADCMD_OBJ_560);

INCLUDE_ASM("asm/nonmatchings/main", PADCMD_OBJ_5C4);

INCLUDE_ASM("asm/nonmatchings/main", PADCMD_OBJ_608);

void PADCMD_OBJ_60C(void) {
}

INCLUDE_ASM("asm/nonmatchings/main", _padSetActAlign);

INCLUDE_ASM("asm/nonmatchings/main", PADCMD_OBJ_67C);

INCLUDE_ASM("asm/nonmatchings/main", PADCMD_OBJ_698);

INCLUDE_ASM("asm/nonmatchings/main", PADCMD_OBJ_72C);

INCLUDE_ASM("asm/nonmatchings/main", _padSetMainMode);

INCLUDE_ASM("asm/nonmatchings/main", PADCMD_OBJ_7F8);

void PADCMD_OBJ_844(void) {
}

INCLUDE_ASM("asm/nonmatchings/main", PADCMD_OBJ_84C);

INCLUDE_ASM("asm/nonmatchings/main", PADCMD_OBJ_898);

INCLUDE_ASM("asm/nonmatchings/main", PADCMD_OBJ_89C);

INCLUDE_ASM("asm/nonmatchings/main", _padCmdParaMode);

INCLUDE_ASM("asm/nonmatchings/main", PADCMD_OBJ_8CC);

INCLUDE_ASM("asm/nonmatchings/main", PADCMD_OBJ_8E0);

INCLUDE_ASM("asm/nonmatchings/main", PADCMD_OBJ_900);

INCLUDE_ASM("asm/nonmatchings/main", PADCMD_OBJ_920);

INCLUDE_ASM("asm/nonmatchings/main", PADCMD_OBJ_940);

INCLUDE_ASM("asm/nonmatchings/main", func_00068DB0);

INCLUDE_ASM("asm/nonmatchings/main", func_00068DF0);

INCLUDE_ASM("asm/nonmatchings/main", func_00068EC8);

INCLUDE_ASM("asm/nonmatchings/main", func_00068F88);

INCLUDE_ASM("asm/nonmatchings/main", func_00069014);

INCLUDE_ASM("asm/nonmatchings/main", PadInitDirect);

INCLUDE_ASM("asm/nonmatchings/main", PADPORTD_OBJ_160);

INCLUDE_ASM("asm/nonmatchings/main", PADPORTD_OBJ_1C8);

INCLUDE_ASM("asm/nonmatchings/main", PADPORTD_OBJ_23C);

INCLUDE_ASM("asm/nonmatchings/main", PADPORTD_OBJ_298);

INCLUDE_ASM("asm/nonmatchings/main", PADPORTD_OBJ_2BC);

INCLUDE_ASM("asm/nonmatchings/main", PADPORTD_OBJ_2CC);

INCLUDE_ASM("asm/nonmatchings/main", PADPORTD_OBJ_330);

INCLUDE_ASM("asm/nonmatchings/main", PADPORTD_OBJ_35C);

void PADPORTD_OBJ_380(void) {
}

INCLUDE_ASM("asm/nonmatchings/main", PADPORTD_OBJ_388);

INCLUDE_ASM("asm/nonmatchings/main", PADPORTD_OBJ_45C);

INCLUDE_ASM("asm/nonmatchings/main", PADPORTD_OBJ_4A8);

INCLUDE_ASM("asm/nonmatchings/main", PADPORTD_OBJ_5F4);

INCLUDE_ASM("asm/nonmatchings/main", PADPORTD_OBJ_604);

INCLUDE_ASM("asm/nonmatchings/main", PADPORTD_OBJ_63C);

INCLUDE_ASM("asm/nonmatchings/main", _padInitDirSeq);

INCLUDE_ASM("asm/nonmatchings/main", PADSEQD_OBJ_34);

INCLUDE_ASM("asm/nonmatchings/main", PADSEQD_OBJ_D0);

INCLUDE_ASM("asm/nonmatchings/main", PADSEQD_OBJ_F8);

INCLUDE_ASM("asm/nonmatchings/main", PADSEQD_OBJ_108);

INCLUDE_ASM("asm/nonmatchings/main", PADSEQD_OBJ_1A0);

INCLUDE_ASM("asm/nonmatchings/main", PADSEQD_OBJ_30C);

INCLUDE_ASM("asm/nonmatchings/main", PADSEQD_OBJ_320);

INCLUDE_ASM("asm/nonmatchings/main", PADSEQD_OBJ_348);

INCLUDE_ASM("asm/nonmatchings/main", PADSEQD_OBJ_358);

INCLUDE_ASM("asm/nonmatchings/main", _dirFailAuto);

INCLUDE_ASM("asm/nonmatchings/main", PADSEQD_OBJ_438);

INCLUDE_ASM("asm/nonmatchings/main", PADSEQD_OBJ_448);

INCLUDE_ASM("asm/nonmatchings/main", func_00069E70);

INCLUDE_ASM("asm/nonmatchings/main", func_00069E90);

INCLUDE_ASM("asm/nonmatchings/main", func_00069F30);

INCLUDE_ASM("asm/nonmatchings/main", PCcreat);

INCLUDE_ASM("asm/nonmatchings/main", start);

INCLUDE_ASM("asm/nonmatchings/main", __main);

INCLUDE_ASM("asm/nonmatchings/main", __do_global_dtors);

INCLUDE_ASM("asm/nonmatchings/main", InitHeap);

INCLUDE_ASM("asm/nonmatchings/main", PCread);

INCLUDE_ASM("asm/nonmatchings/main", READ_OBJ_94);

INCLUDE_ASM("asm/nonmatchings/main", _SN_write);

INCLUDE_ASM("asm/nonmatchings/main", SsUtReverbOff);

INCLUDE_ASM("asm/nonmatchings/main", _SpuInit);

INCLUDE_ASM("asm/nonmatchings/main", SpuStart);

INCLUDE_ASM("asm/nonmatchings/main", OpenEvent);

INCLUDE_ASM("asm/nonmatchings/main", EnableEvent);

INCLUDE_ASM("asm/nonmatchings/main", _spu_init);

INCLUDE_ASM("asm/nonmatchings/main", SPU_OBJ_D4);

INCLUDE_ASM("asm/nonmatchings/main", SPU_OBJ_280);

INCLUDE_ASM("asm/nonmatchings/main", SPU_OBJ_390);

INCLUDE_ASM("asm/nonmatchings/main", SPU_OBJ_424);

INCLUDE_ASM("asm/nonmatchings/main", _spu_FiDMA);

INCLUDE_ASM("asm/nonmatchings/main", SPU_OBJ_4EC);

INCLUDE_ASM("asm/nonmatchings/main", _spu_Fr_);

INCLUDE_ASM("asm/nonmatchings/main", _spu_t);

INCLUDE_ASM("asm/nonmatchings/main", SPU_OBJ_78C);

INCLUDE_ASM("asm/nonmatchings/main", SPU_OBJ_814);

INCLUDE_ASM("asm/nonmatchings/main", _spu_Fw);

INCLUDE_ASM("asm/nonmatchings/main", SPU_OBJ_894);

INCLUDE_ASM("asm/nonmatchings/main", _spu_Fr);

INCLUDE_ASM("asm/nonmatchings/main", _spu_FsetRXX);

void SPU_OBJ_948(void) {
}

INCLUDE_ASM("asm/nonmatchings/main", _spu_FsetRXXa);

void SPU_OBJ_9EC(void) {
}

INCLUDE_ASM("asm/nonmatchings/main", _spu_FgetRXXa);

void SPU_OBJ_A28(void) {
}

INCLUDE_ASM("asm/nonmatchings/main", _spu_FsetPCR);

INCLUDE_ASM("asm/nonmatchings/main", SPU_OBJ_A7C);

INCLUDE_ASM("asm/nonmatchings/main", SPU_OBJ_A88);

INCLUDE_ASM("asm/nonmatchings/main", SPU_OBJ_AB0);

INCLUDE_ASM("asm/nonmatchings/main", _spu_Fw1ts);

INCLUDE_ASM("asm/nonmatchings/main", func_0006AE54);

INCLUDE_ASM("asm/nonmatchings/main", SPU_OBJ_B18);

INCLUDE_ASM("asm/nonmatchings/main", func_0006AEA8);

INCLUDE_ASM("asm/nonmatchings/main", SpuSetReverb);

INCLUDE_ASM("asm/nonmatchings/main", S_SR_OBJ_B0);

INCLUDE_ASM("asm/nonmatchings/main", S_SR_OBJ_B4);

INCLUDE_ASM("asm/nonmatchings/main", _SpuIsInAllocateArea);

INCLUDE_ASM("asm/nonmatchings/main", S_M_UTIL_OBJ_2C);

void S_M_UTIL_OBJ_78(void) {
}

INCLUDE_ASM("asm/nonmatchings/main", _SpuIsInAllocateArea_);

INCLUDE_ASM("asm/nonmatchings/main", S_M_UTIL_OBJ_B8);

INCLUDE_ASM("asm/nonmatchings/main", S_M_UTIL_OBJ_104);

INCLUDE_ASM("asm/nonmatchings/main", SpuSetReverbModeParam);

INCLUDE_ASM("asm/nonmatchings/main", S_SRMP_OBJ_158);

INCLUDE_ASM("asm/nonmatchings/main", S_SRMP_OBJ_168);

INCLUDE_ASM("asm/nonmatchings/main", S_SRMP_OBJ_31C);

INCLUDE_ASM("asm/nonmatchings/main", S_SRMP_OBJ_400);

INCLUDE_ASM("asm/nonmatchings/main", S_SRMP_OBJ_424);

INCLUDE_ASM("asm/nonmatchings/main", S_SRMP_OBJ_4A4);

INCLUDE_ASM("asm/nonmatchings/main", _spu_setReverbAttr);

INCLUDE_ASM("asm/nonmatchings/main", SpuSetReverbDepth);

INCLUDE_ASM("asm/nonmatchings/main", func_0006BAE8);

INCLUDE_ASM("asm/nonmatchings/main", _SpuSetAnyVoice);

INCLUDE_ASM("asm/nonmatchings/main", S_SAV_OBJ_130);

INCLUDE_ASM("asm/nonmatchings/main", S_SAV_OBJ_200);

INCLUDE_ASM("asm/nonmatchings/main", S_SAV_OBJ_2A4);

INCLUDE_ASM("asm/nonmatchings/main", S_SAV_OBJ_2AC);

INCLUDE_ASM("asm/nonmatchings/main", S_SAV_OBJ_2B4);

INCLUDE_ASM("asm/nonmatchings/main", SpuClearReverbWorkArea);

INCLUDE_ASM("asm/nonmatchings/main", S_CRWA_OBJ_9C);

INCLUDE_ASM("asm/nonmatchings/main", S_CRWA_OBJ_170);

INCLUDE_ASM("asm/nonmatchings/main", WaitEvent);

INCLUDE_ASM("asm/nonmatchings/main", SpuSetKey);

INCLUDE_ASM("asm/nonmatchings/main", S_SK_OBJ_1AC);

INCLUDE_ASM("asm/nonmatchings/main", S_SK_OBJ_1B4);

INCLUDE_ASM("asm/nonmatchings/main", SpuRead);

INCLUDE_ASM("asm/nonmatchings/main", SpuSetTransferStartAddr);

INCLUDE_ASM("asm/nonmatchings/main", S_STSA_OBJ_4C);

INCLUDE_ASM("asm/nonmatchings/main", SpuIsTransferCompleted);

INCLUDE_ASM("asm/nonmatchings/main", S_ITC_OBJ_88);

INCLUDE_ASM("asm/nonmatchings/main", S_ITC_OBJ_90);

INCLUDE_ASM("asm/nonmatchings/main", TestEvent);

INCLUDE_ASM("asm/nonmatchings/main", SpuSetCommonAttr);

INCLUDE_ASM("asm/nonmatchings/main", S_SCA_OBJ_58);

INCLUDE_ASM("asm/nonmatchings/main", S_SCA_OBJ_60);

INCLUDE_ASM("asm/nonmatchings/main", S_SCA_OBJ_68);

INCLUDE_ASM("asm/nonmatchings/main", S_SCA_OBJ_70);

INCLUDE_ASM("asm/nonmatchings/main", S_SCA_OBJ_78);

INCLUDE_ASM("asm/nonmatchings/main", S_SCA_OBJ_80);

INCLUDE_ASM("asm/nonmatchings/main", S_SCA_OBJ_88);

INCLUDE_ASM("asm/nonmatchings/main", S_SCA_OBJ_90);

INCLUDE_ASM("asm/nonmatchings/main", S_SCA_OBJ_98);

INCLUDE_ASM("asm/nonmatchings/main", S_SCA_OBJ_118);

INCLUDE_ASM("asm/nonmatchings/main", S_SCA_OBJ_120);

INCLUDE_ASM("asm/nonmatchings/main", S_SCA_OBJ_128);

INCLUDE_ASM("asm/nonmatchings/main", S_SCA_OBJ_130);

INCLUDE_ASM("asm/nonmatchings/main", S_SCA_OBJ_138);

INCLUDE_ASM("asm/nonmatchings/main", S_SCA_OBJ_140);

INCLUDE_ASM("asm/nonmatchings/main", S_SCA_OBJ_148);

INCLUDE_ASM("asm/nonmatchings/main", S_SCA_OBJ_150);

INCLUDE_ASM("asm/nonmatchings/main", S_SCA_OBJ_158);

INCLUDE_ASM("asm/nonmatchings/main", S_SCA_OBJ_274);

INCLUDE_ASM("asm/nonmatchings/main", S_SCA_OBJ_2C8);

INCLUDE_ASM("asm/nonmatchings/main", S_SCA_OBJ_31C);

INCLUDE_ASM("asm/nonmatchings/main", S_SCA_OBJ_370);

INCLUDE_ASM("asm/nonmatchings/main", SpuRGetAllKeysStatus);

INCLUDE_ASM("asm/nonmatchings/main", SR_GAKS_OBJ_B8);

void SR_GAKS_OBJ_CC(void) {
}

INCLUDE_ASM("asm/nonmatchings/main", SpuGetAllKeysStatus);

INCLUDE_ASM("asm/nonmatchings/main", SR_GAKS_OBJ_144);

INCLUDE_ASM("asm/nonmatchings/main", SpuSetVoiceAttr);

INCLUDE_ASM("asm/nonmatchings/main", S_SVA_OBJ_13C);

INCLUDE_ASM("asm/nonmatchings/main", S_SVA_OBJ_144);

INCLUDE_ASM("asm/nonmatchings/main", S_SVA_OBJ_14C);

INCLUDE_ASM("asm/nonmatchings/main", S_SVA_OBJ_154);

INCLUDE_ASM("asm/nonmatchings/main", S_SVA_OBJ_15C);

INCLUDE_ASM("asm/nonmatchings/main", S_SVA_OBJ_164);

INCLUDE_ASM("asm/nonmatchings/main", S_SVA_OBJ_16C);

INCLUDE_ASM("asm/nonmatchings/main", S_SVA_OBJ_170);

INCLUDE_ASM("asm/nonmatchings/main", S_SVA_OBJ_1A0);

INCLUDE_ASM("asm/nonmatchings/main", S_SVA_OBJ_21C);

INCLUDE_ASM("asm/nonmatchings/main", S_SVA_OBJ_224);

INCLUDE_ASM("asm/nonmatchings/main", S_SVA_OBJ_22C);

INCLUDE_ASM("asm/nonmatchings/main", S_SVA_OBJ_234);

INCLUDE_ASM("asm/nonmatchings/main", S_SVA_OBJ_23C);

INCLUDE_ASM("asm/nonmatchings/main", S_SVA_OBJ_244);

INCLUDE_ASM("asm/nonmatchings/main", S_SVA_OBJ_24C);

INCLUDE_ASM("asm/nonmatchings/main", S_SVA_OBJ_250);

INCLUDE_ASM("asm/nonmatchings/main", S_SVA_OBJ_280);

INCLUDE_ASM("asm/nonmatchings/main", S_SVA_OBJ_480);

INCLUDE_ASM("asm/nonmatchings/main", S_SVA_OBJ_5C0);

INCLUDE_ASM("asm/nonmatchings/main", _spu_2pitch);

INCLUDE_ASM("asm/nonmatchings/main", _spu_note2pitch);

INCLUDE_ASM("asm/nonmatchings/main", S_N2P_OBJ_118);

INCLUDE_ASM("asm/nonmatchings/main", _spu_pitch2note);

INCLUDE_ASM("asm/nonmatchings/main", S_N2P_OBJ_200);

INCLUDE_ASM("asm/nonmatchings/main", SpuGetVoiceVolume);

INCLUDE_ASM("asm/nonmatchings/main", S_GVV_OBJ_38);

void S_GVV_OBJ_58(void) {
}

INCLUDE_ASM("asm/nonmatchings/main", __divdf3);

INCLUDE_ASM("asm/nonmatchings/main", DIVDF3_OBJ_24C);

INCLUDE_ASM("asm/nonmatchings/main", DIVDF3_OBJ_2B4);

INCLUDE_ASM("asm/nonmatchings/main", _comp_mant);

void DIVDF3_OBJ_328(void) {
}

INCLUDE_ASM("asm/nonmatchings/main", _add_mant_d);

INCLUDE_ASM("asm/nonmatchings/main", _dbl_shift);

INCLUDE_ASM("asm/nonmatchings/main", DBSHIFT_OBJ_20);

INCLUDE_ASM("asm/nonmatchings/main", _dbl_shift_us);

INCLUDE_ASM("asm/nonmatchings/main", DBSHIFTU_OBJ_20);

INCLUDE_ASM("asm/nonmatchings/main", __fixdfsi);

INCLUDE_ASM("asm/nonmatchings/main", FIXDFSI_OBJ_D4);

INCLUDE_ASM("asm/nonmatchings/main", FIXDFSI_OBJ_E0);

INCLUDE_ASM("asm/nonmatchings/main", __floatsidf);

INCLUDE_ASM("asm/nonmatchings/main", FLTSIDF_OBJ_DC);

INCLUDE_ASM("asm/nonmatchings/main", _mainasu);

INCLUDE_ASM("asm/nonmatchings/main", __muldf3);

INCLUDE_ASM("asm/nonmatchings/main", MULDF3_OBJ_278);

INCLUDE_ASM("asm/nonmatchings/main", MULDF3_OBJ_2DC);

INCLUDE_ASM("asm/nonmatchings/main", _mul_mant_d);

INCLUDE_ASM("asm/nonmatchings/main", _err_math);

INCLUDE_ASM("asm/nonmatchings/main", FERR_OBJ_4C);

INCLUDE_ASM("asm/nonmatchings/main", FERR_OBJ_54);

INCLUDE_ASM("asm/nonmatchings/main", bcopy);

INCLUDE_ASM("asm/nonmatchings/main", bzero);

void BZERO_OBJ_28(void) {
}

INCLUDE_ASM("asm/nonmatchings/main", toupper);

INCLUDE_ASM("asm/nonmatchings/main", tolower);

INCLUDE_ASM("asm/nonmatchings/main", memcpy);

INCLUDE_ASM("asm/nonmatchings/main", memset);

void MEMSET_OBJ_28(void) {
}

INCLUDE_ASM("asm/nonmatchings/main", rand);

INCLUDE_ASM("asm/nonmatchings/main", srand);

INCLUDE_ASM("asm/nonmatchings/main", strcmp);

INCLUDE_ASM("asm/nonmatchings/main", STRCMP_OBJ_5C);

INCLUDE_ASM("asm/nonmatchings/main", func_0006DF38);

INCLUDE_ASM("asm/nonmatchings/main", strncmp);

void STRNCMP_OBJ_78(void) {
}

INCLUDE_ASM("asm/nonmatchings/main", printf);

INCLUDE_ASM("asm/nonmatchings/main", prnt);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_50);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_7C);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_AC);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_BC);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_C4);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_E0);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_E8);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_F0);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_168);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_178);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_180);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_1DC);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_1E4);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_1EC);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_1F4);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_210);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_214);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_244);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_258);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_294);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_298);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_2CC);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_2DC);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_334);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_33C);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_340);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_374);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_380);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_3B4);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_3C8);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_3CC);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_46C);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_58C);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_630);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_644);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_65C);

INCLUDE_ASM("asm/nonmatchings/main", PRNT_OBJ_664);

INCLUDE_ASM("asm/nonmatchings/main", memchr);

INCLUDE_ASM("asm/nonmatchings/main", MEMCHR_OBJ_20);

void MEMCHR_OBJ_48(void) {
}

INCLUDE_ASM("asm/nonmatchings/main", _putchar);

INCLUDE_ASM("asm/nonmatchings/main", PUTCHAR_OBJ_40);

INCLUDE_ASM("asm/nonmatchings/main", PUTCHAR_OBJ_9C);

INCLUDE_ASM("asm/nonmatchings/main", _putchar_flash);

INCLUDE_ASM("asm/nonmatchings/main", putchar);

INCLUDE_ASM("asm/nonmatchings/main", PUTCHAR_OBJ_178);

INCLUDE_ASM("asm/nonmatchings/main", PUTCHAR_OBJ_1D4);

INCLUDE_ASM("asm/nonmatchings/main", write);

INCLUDE_ASM("asm/nonmatchings/main", sprintf);

INCLUDE_ASM("asm/nonmatchings/main", SPRINTF_OBJ_90);

INCLUDE_ASM("asm/nonmatchings/main", SPRINTF_OBJ_1BC);

INCLUDE_ASM("asm/nonmatchings/main", SPRINTF_OBJ_258);

INCLUDE_ASM("asm/nonmatchings/main", SPRINTF_OBJ_29C);

INCLUDE_ASM("asm/nonmatchings/main", SPRINTF_OBJ_2C0);

INCLUDE_ASM("asm/nonmatchings/main", SPRINTF_OBJ_2CC);

INCLUDE_ASM("asm/nonmatchings/main", SPRINTF_OBJ_2D8);

INCLUDE_ASM("asm/nonmatchings/main", SPRINTF_OBJ_2E4);

INCLUDE_ASM("asm/nonmatchings/main", SPRINTF_OBJ_304);

INCLUDE_ASM("asm/nonmatchings/main", SPRINTF_OBJ_35C);

INCLUDE_ASM("asm/nonmatchings/main", SPRINTF_OBJ_390);

INCLUDE_ASM("asm/nonmatchings/main", SPRINTF_OBJ_47C);

INCLUDE_ASM("asm/nonmatchings/main", SPRINTF_OBJ_57C);

INCLUDE_ASM("asm/nonmatchings/main", SPRINTF_OBJ_590);

INCLUDE_ASM("asm/nonmatchings/main", SPRINTF_OBJ_59C);

INCLUDE_ASM("asm/nonmatchings/main", SPRINTF_OBJ_5A4);

INCLUDE_ASM("asm/nonmatchings/main", SPRINTF_OBJ_6A8);

INCLUDE_ASM("asm/nonmatchings/main", SPRINTF_OBJ_6C8);

INCLUDE_ASM("asm/nonmatchings/main", SPRINTF_OBJ_754);

INCLUDE_ASM("asm/nonmatchings/main", SPRINTF_OBJ_788);

INCLUDE_ASM("asm/nonmatchings/main", SPRINTF_OBJ_7A0);

INCLUDE_ASM("asm/nonmatchings/main", SPRINTF_OBJ_82C);

INCLUDE_ASM("asm/nonmatchings/main", memmove);

INCLUDE_ASM("asm/nonmatchings/main", MEMMOVE_OBJ_64);

INCLUDE_RODATA("asm/nonmatchings/main", jtbl_00012050);

INCLUDE_RODATA("asm/nonmatchings/main", D_00012054);

INCLUDE_ASM("asm/nonmatchings/main", puts);

INCLUDE_ASM("asm/nonmatchings/main", PUTS_OBJ_28);

INCLUDE_ASM("asm/nonmatchings/main", setjmp);

INCLUDE_ASM("asm/nonmatchings/main", longjmp);

INCLUDE_ASM("asm/nonmatchings/main", SIOHANDL_OBJ_0);

INCLUDE_ASM("asm/nonmatchings/main", SIOHANDL_OBJ_180);

INCLUDE_ASM("asm/nonmatchings/main", SIOHANDL_OBJ_1BC);

INCLUDE_ASM("asm/nonmatchings/main", SIOHANDL_OBJ_1E4);

INCLUDE_ASM("asm/nonmatchings/main", SIOHANDL_OBJ_208);

INCLUDE_ASM("asm/nonmatchings/main", SIOHANDL_OBJ_214);

INCLUDE_ASM("asm/nonmatchings/main", SIOHANDL_OBJ_23C);

INCLUDE_ASM("asm/nonmatchings/main", SIOHANDL_OBJ_258);

INCLUDE_ASM("asm/nonmatchings/main", SIOHANDL_OBJ_26C);

INCLUDE_ASM("asm/nonmatchings/main", SIOHANDL_OBJ_294);

INCLUDE_ASM("asm/nonmatchings/main", SIOHANDL_OBJ_2DC);

INCLUDE_ASM("asm/nonmatchings/main", SIOHANDL_OBJ_308);

INCLUDE_ASM("asm/nonmatchings/main", SIOHANDL_OBJ_328);

INCLUDE_ASM("asm/nonmatchings/main", SIOHANDL_OBJ_338);

INCLUDE_ASM("asm/nonmatchings/main", SIOHANDL_OBJ_440);

INCLUDE_ASM("asm/nonmatchings/main", SIOHANDL_OBJ_444);

INCLUDE_ASM("asm/nonmatchings/main", SIOHANDL_OBJ_454);

INCLUDE_ASM("asm/nonmatchings/main", SIOHANDL_OBJ_51C);

INCLUDE_ASM("asm/nonmatchings/main", SIOHANDL_OBJ_524);

INCLUDE_ASM("asm/nonmatchings/main", siocons);

INCLUDE_ASM("asm/nonmatchings/main", DelSIO);

INCLUDE_ASM("asm/nonmatchings/main", SIOHANDL_OBJ_628);

INCLUDE_ASM("asm/nonmatchings/main", AddSIO);

INCLUDE_ASM("asm/nonmatchings/main", SIOHANDL_OBJ_6D0);

INCLUDE_ASM("asm/nonmatchings/main", SIOHANDL_OBJ_780);

INCLUDE_ASM("asm/nonmatchings/main", SIOHANDL_OBJ_850);

INCLUDE_ASM("asm/nonmatchings/main", SIOHANDL_OBJ_91C);

INCLUDE_ASM("asm/nonmatchings/main", SIOHANDL_OBJ_930);

INCLUDE_ASM("asm/nonmatchings/main", open);

INCLUDE_ASM("asm/nonmatchings/main", close);

INCLUDE_ASM("asm/nonmatchings/main", ioctl);

INCLUDE_ASM("asm/nonmatchings/main", AddDrv);

INCLUDE_ASM("asm/nonmatchings/main", DelDrv);

INCLUDE_ASM("asm/nonmatchings/main", _cdevinput);

INCLUDE_ASM("asm/nonmatchings/main", _cdevscan);

INCLUDE_ASM("asm/nonmatchings/main", _circgetc);

INCLUDE_ASM("asm/nonmatchings/main", _ioabort);

INCLUDE_ASM("asm/nonmatchings/main", add_nullcon_driver);

INCLUDE_RODATA("asm/nonmatchings/main", D_0001213C);

INCLUDE_RODATA("asm/nonmatchings/main", D_00012148);

INCLUDE_RODATA("asm/nonmatchings/main", D_0001214C);

INCLUDE_ASM("asm/nonmatchings/main", _sio_control);

INCLUDE_ASM("asm/nonmatchings/main", SIO_OBJ_48);

INCLUDE_ASM("asm/nonmatchings/main", SIO_OBJ_60);

INCLUDE_ASM("asm/nonmatchings/main", SIO_OBJ_78);

INCLUDE_ASM("asm/nonmatchings/main", SIO_OBJ_90);

INCLUDE_ASM("asm/nonmatchings/main", SIO_OBJ_D8);

INCLUDE_ASM("asm/nonmatchings/main", SIO_OBJ_24C);

INCLUDE_ASM("asm/nonmatchings/main", SIO_OBJ_250);

INCLUDE_ASM("asm/nonmatchings/main", func_0006FF98);

INCLUDE_ASM("asm/nonmatchings/main", func_0006FFBC);

INCLUDE_ASM("asm/nonmatchings/main", func_0006FFE4);

INCLUDE_ASM("asm/nonmatchings/main", func_00070010);

INCLUDE_ASM("asm/nonmatchings/main", func_00070030);

INCLUDE_ASM("asm/nonmatchings/main", func_00070080);

INCLUDE_ASM("asm/nonmatchings/main", func_000700C8);

INCLUDE_ASM("asm/nonmatchings/main", func_0007012C);

INCLUDE_ASM("asm/nonmatchings/main", func_000702E4);

INCLUDE_RODATA("asm/nonmatchings/main", D_00012178);

INCLUDE_ASM("asm/nonmatchings/main", func_00070348);

INCLUDE_ASM("asm/nonmatchings/main", func_0007056C);

INCLUDE_ASM("asm/nonmatchings/main", func_0007069C);

INCLUDE_ASM("asm/nonmatchings/main", func_000706E4);

INCLUDE_ASM("asm/nonmatchings/main", func_00070798);

INCLUDE_ASM("asm/nonmatchings/main", func_000708D0);

INCLUDE_ASM("asm/nonmatchings/main", func_00070984);

INCLUDE_ASM("asm/nonmatchings/main", func_00070ABC);

INCLUDE_ASM("asm/nonmatchings/main", func_00070BDC);

INCLUDE_ASM("asm/nonmatchings/main", func_00070CE4);

INCLUDE_ASM("asm/nonmatchings/main", func_00070E04);

INCLUDE_ASM("asm/nonmatchings/main", func_00070F0C);

INCLUDE_ASM("asm/nonmatchings/main", func_00071118);

INCLUDE_ASM("asm/nonmatchings/main", func_0007112C);

INCLUDE_ASM("asm/nonmatchings/main", func_0007123C);

INCLUDE_ASM("asm/nonmatchings/main", func_000713A8);

INCLUDE_ASM("asm/nonmatchings/main", func_000714C4);

INCLUDE_ASM("asm/nonmatchings/main", func_0007154C);

INCLUDE_ASM("asm/nonmatchings/main", func_000715FC);

INCLUDE_ASM("asm/nonmatchings/main", func_00071650);

INCLUDE_RODATA("asm/nonmatchings/main", D_00012220);

INCLUDE_RODATA("asm/nonmatchings/main", D_00012248);

INCLUDE_RODATA("asm/nonmatchings/main", D_0001226C);

INCLUDE_RODATA("asm/nonmatchings/main", D_00012298);

INCLUDE_RODATA("asm/nonmatchings/main", D_000122C8);

INCLUDE_ASM("asm/nonmatchings/main", func_000716D8);

INCLUDE_ASM("asm/nonmatchings/main", lseek);

INCLUDE_ASM("asm/nonmatchings/main", read);

INCLUDE_ASM("asm/nonmatchings/main", format);

INCLUDE_ASM("asm/nonmatchings/main", nextfile);

INCLUDE_ASM("asm/nonmatchings/main", erase);

INCLUDE_ASM("asm/nonmatchings/main", firstfile);

INCLUDE_ASM("asm/nonmatchings/main", FIRST_OBJ_D0);

INCLUDE_ASM("asm/nonmatchings/main", FIRST_OBJ_174);

INCLUDE_ASM("asm/nonmatchings/main", FIRST_OBJ_180);

INCLUDE_ASM("asm/nonmatchings/main", FIRST_OBJ_19C);

INCLUDE_ASM("asm/nonmatchings/main", FIRST_OBJ_25C);

INCLUDE_ASM("asm/nonmatchings/main", firstfile2);

INCLUDE_ASM("asm/nonmatchings/main", strcat);

INCLUDE_ASM("asm/nonmatchings/main", STRCAT_OBJ_8C);

INCLUDE_ASM("asm/nonmatchings/main", _card_info);

INCLUDE_ASM("asm/nonmatchings/main", _card_load);

INCLUDE_ASM("asm/nonmatchings/main", _card_write);

INCLUDE_ASM("asm/nonmatchings/main", _new_card);

INCLUDE_ASM("asm/nonmatchings/main", _card_clear);

INCLUDE_ASM("asm/nonmatchings/main", func_00071B64);

INCLUDE_ASM("asm/nonmatchings/main", func_00071B74);

INCLUDE_ASM("asm/nonmatchings/main", func_00071BF4);

INCLUDE_ASM("asm/nonmatchings/main", func_00071C68);

INCLUDE_ASM("asm/nonmatchings/main", func_00071C78);

INCLUDE_ASM("asm/nonmatchings/main", func_00071C8C);

INCLUDE_ASM("asm/nonmatchings/main", func_00071CA0);

INCLUDE_ASM("asm/nonmatchings/main", func_00071CB4);

INCLUDE_ASM("asm/nonmatchings/main", func_00071CC8);

INCLUDE_ASM("asm/nonmatchings/main", func_00071CDC);

INCLUDE_ASM("asm/nonmatchings/main", func_00071CF0);

INCLUDE_ASM("asm/nonmatchings/main", func_00071D04);

INCLUDE_ASM("asm/nonmatchings/main", func_00071D18);

INCLUDE_ASM("asm/nonmatchings/main", func_00071D48);

INCLUDE_ASM("asm/nonmatchings/main", func_00071F40);

INCLUDE_ASM("asm/nonmatchings/main", func_00071F60);

INCLUDE_ASM("asm/nonmatchings/main", func_00072018);

INCLUDE_ASM("asm/nonmatchings/main", func_00072108);

INCLUDE_ASM("asm/nonmatchings/main", func_000721D4);

INCLUDE_ASM("asm/nonmatchings/main", func_000722A0);

INCLUDE_ASM("asm/nonmatchings/main", func_000722DC);

INCLUDE_ASM("asm/nonmatchings/main", _bu_init);

INCLUDE_ASM("asm/nonmatchings/main", CloseEvent);

INCLUDE_ASM("asm/nonmatchings/main", func_00072338);

INCLUDE_ASM("asm/nonmatchings/main", func_000723A4);

INCLUDE_ASM("asm/nonmatchings/main", func_000723DC);

INCLUDE_ASM("asm/nonmatchings/main", SetInitPadFlag);

INCLUDE_ASM("asm/nonmatchings/main", ReadInitPadFlag);

INCLUDE_ASM("asm/nonmatchings/main", PAD_init);

INCLUDE_ASM("asm/nonmatchings/main", InitPAD);

INCLUDE_ASM("asm/nonmatchings/main", StartPAD);

INCLUDE_ASM("asm/nonmatchings/main", StopPAD);

INCLUDE_ASM("asm/nonmatchings/main", PAD_OBJ_1A4);

INCLUDE_ASM("asm/nonmatchings/main", PAD_OBJ_21C);

INCLUDE_ASM("asm/nonmatchings/main", PAD_OBJ_254);

INCLUDE_ASM("asm/nonmatchings/main", PAD_OBJ_2BC);

INCLUDE_ASM("asm/nonmatchings/main", InitPAD2);

INCLUDE_ASM("asm/nonmatchings/main", StartPAD2);

INCLUDE_ASM("asm/nonmatchings/main", StopPAD2);

INCLUDE_ASM("asm/nonmatchings/main", PAD_init2);

INCLUDE_ASM("asm/nonmatchings/main", EnablePAD);

INCLUDE_ASM("asm/nonmatchings/main", DisablePAD);

INCLUDE_ASM("asm/nonmatchings/main", _patch_pad);

INCLUDE_ASM("asm/nonmatchings/main", _remove_ChgclrPAD);

INCLUDE_ASM("asm/nonmatchings/main", InitCARD2);

INCLUDE_ASM("asm/nonmatchings/main", StartCARD2);

INCLUDE_ASM("asm/nonmatchings/main", StopCARD2);

INCLUDE_ASM("asm/nonmatchings/main", func_000728B4);

INCLUDE_ASM("asm/nonmatchings/main", func_000728F8);

INCLUDE_ASM("asm/nonmatchings/main", _patch_card);

INCLUDE_ASM("asm/nonmatchings/main", _patch_card2);

INCLUDE_ASM("asm/nonmatchings/main", _copy_memcard_patch);

INCLUDE_ASM("asm/nonmatchings/main", func_00072A58);
