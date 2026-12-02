
typedef unsigned char u_char;
typedef unsigned short u_short;
typedef unsigned int u_int;
typedef unsigned long u_long;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef struct _physadr
{
  int r[1];
} *physadr;
typedef struct label_t
{
  int val[12];
} label_t;
typedef struct _quad
{
  long val[2];
} quad;
typedef long daddr_t;
typedef char *caddr_t;
typedef long *qaddr_t;
typedef u_long ino_t;
typedef long swblk_t;
typedef unsigned int size_t;
typedef long time_t;
typedef short dev_t;
typedef long off_t;
typedef u_short uid_t;
typedef u_short gid_t;
struct ToT
{
  unsigned long *head;
  long size;
};
struct TCBH
{
  struct TCB *entry;
  long flag;
};
struct TCB
{
  long status;
  long mode;
  unsigned long reg[40];
  long system[6];
};
struct EvCB
{
  unsigned long desc;
  long status;
  long spec;
  long mode;
  long (*FHandler)();
  long system[2];
};
struct EXEC
{
  unsigned long pc0;
  unsigned long gp0;
  unsigned long t_addr;
  unsigned long t_size;
  unsigned long d_addr;
  unsigned long d_size;
  unsigned long b_addr;
  unsigned long b_size;
  unsigned long s_addr;
  unsigned long s_size;
  unsigned long sp;
  unsigned long fp;
  unsigned long gp;
  unsigned long ret;
  unsigned long base;
};
struct XF_HDR
{
  char key[8];
  unsigned long text;
  unsigned long data;
  struct EXEC exec;
  char title[60];
};
struct DIRENTRY
{
  char name[20];
  long attr;
  long size;
  struct DIRENTRY *next;
  long head;
  char system[4];
};
extern struct ToT SysToT[32];
extern long SysClearRCnt[];
extern long SetRCnt(unsigned long, unsigned short, long);
extern long GetRCnt(unsigned long);
extern long ResetRCnt(unsigned long);
extern long StartRCnt(unsigned long);
extern long StopRCnt(unsigned long);
extern long OpenEvent(unsigned long, long, long, long (*func)());
extern long CloseEvent(long);
extern long WaitEvent(long);
extern long TestEvent(long);
extern long EnableEvent(long);
extern long DisableEvent(long);
extern void DeliverEvent(unsigned long, unsigned long);
extern void UnDeliverEvent(unsigned long, unsigned long);
extern long OpenTh(long (*func)(), unsigned long, unsigned long);
extern int CloseTh(long);
extern int ChangeTh(long);
extern long open(char *, unsigned long);
extern long close(long);
extern long lseek(long, long, long);
extern long read(long, void *, long);
extern long write(long, void *, long);
extern long ioctl(long, long, long);
extern struct DIRENTRY *firstfile(char *, struct DIRENTRY *);
extern struct DIRENTRY *nextfile(struct DIRENTRY *);
extern long erase(char *);
extern long undelete(char *);
extern long format(char *);
extern long rename(char *, char *);
extern long cd(char *);
extern long LoadTest(char *, struct EXEC *);
extern long Load(char *, struct EXEC *);
extern long Exec(struct EXEC *, long, char **);
extern long LoadExec(char *, unsigned long, unsigned long);
extern long InitPAD(char *, long, char *, long);
extern long StartPAD(void);
extern void StopPAD(void);
extern long SendPAD(char *, long, char *, long);
extern void EnablePAD(void);
extern void DisablePAD(void);
extern void FlushCache(void);
extern void ReturnFromException(void);
extern int EnterCriticalSection(void);
extern void ExitCriticalSection(void);
extern void Exception(void);
extern void SwEnterCriticalSection(void);
extern void SwExitCriticalSection(void);
extern unsigned long SetSp(unsigned long);
extern unsigned long GetSp(void);
extern unsigned long GetGp(void);
extern unsigned long GetCr(void);
extern unsigned long GetSr(void);
extern unsigned long GetSysSp(void);
extern long SetConf(unsigned long, unsigned long, unsigned long);
extern void GetConf(unsigned long *, unsigned long *, unsigned long *);
extern long _get_errno(void);
extern long _get_error(long);
extern void SystemError(char, long);
extern void SetMem(long);
extern long Krom2RawAdd(unsigned long);
extern long Krom2RawAdd2(unsigned short);
extern void _96_init(void);
extern void _96_remove(void);
extern void _boot(void);
extern void ChangeClearPAD(long);
extern void InitCARD(long val);
extern long StartCARD(void);
extern long StopCARD(void);
extern void _bu_init(void);
extern long _card_info(long chan);
extern long _card_clear(long chan);
extern long _card_load(long chan);
extern long _card_auto(long val);
extern void _new_card(void);
extern long _card_status(long drv);
extern long _card_wait(long drv);
extern unsigned long _card_chan(void);
extern long _card_write(long chan, long block, unsigned char *buf);
extern long _card_read(long chan, long block, unsigned char *buf);
typedef void (*CdlCB)(u_char, u_char *);
typedef struct 
{
  u_char minute;
  u_char second;
  u_char sector;
  u_char track;
} CdlLOC;
typedef struct 
{
  u_char file;
  u_char chan;
  u_short pad;
} CdlFILTER;
typedef struct 
{
  u_char val0;
  u_char val1;
  u_char val2;
  u_char val3;
} CdlATV;
typedef struct 
{
  CdlLOC pos;
  u_long size;
  char name[16];
} CdlFILE;
typedef struct 
{
  u_short id;
  u_short type;
  u_short secCount;
  u_short nSectors;
  u_long frameCount;
  u_long frameSize;
  u_short width;
  u_short height;
  u_long dummy1;
  u_long dummy2;
  CdlLOC loc;
} StHEADER;
void StSetRing(u_long *ring_addr, u_long ring_size);
void StClearRing(void);
void StUnSetRing(void);
void StSetStream(u_long mode, u_long start_frame, u_long end_frame, void (*func1)(), void (*func2)());
void StSetEmulate(u_long *addr, u_long mode, u_long start_frame, u_long end_frame, void (*func1)(), void (*func2)());
u_long StFreeRing(u_long *base);
u_long StGetNext(u_long **addr, u_long **header);
u_long StGetNextS(u_long **addr, u_long **header);
u_short StNextStatus(u_long **addr, u_long **header);
void StRingStatus(short *free_sectors, short *over_sectors);
void StSetMask(u_long mask, u_long start, u_long end);
void StCdInterrupt(void);
int StGetBackloc(CdlLOC *loc);
int StSetChannel(u_long channel);
void CdFlush(void);
CdlFILE *CdSearchFile(CdlFILE *fp, char *name);
CdlLOC *CdIntToPos(int i, CdlLOC *p);
char *CdComstr(u_char com);
char *CdIntstr(u_char intr);
int CdControl(u_char com, u_char *param, u_char *result);
int CdControlB(u_char com, u_char *param, u_char *result);
int CdControlF(u_char com, u_char *param);
int CdGetSector(void *madr, int size);
int CdGetSector2(void *madr, int size);
int CdDataSync(int mode);
int CdGetToc(CdlLOC *loc);
int CdPlay(int mode, int *track, int offset);
int CdMix(CdlATV *vol);
int CdPosToInt(CdlLOC *p);
int CdRead(int sectors, u_long *buf, int mode);
int CdRead2(long mode);
int CdReadFile(char *file, u_long *addr, int nbyte);
int CdReadSync(int mode, u_char *result);
int CdReady(int mode, u_char *result);
int CdSetDebug(int level);
int CdSync(int mode, u_char *result);
void *CdDataCallback(void (*func)());
CdlCB CdReadCallback(CdlCB func);
CdlCB CdReadyCallback(CdlCB func);
CdlCB CdSyncCallback(CdlCB func);
int CdInit(void);
int CdReset(int mode);
int CdStatus(void);
int CdLastCom(void);
CdlLOC *CdLastPos(void);
int CdMode(void);
int CdDiskReady(int mode);
int CdGetDiskType(void);
struct EXEC *CdReadExec(char *file);
void CdReadBreak(void);
int CdReadMode(int mode);
typedef struct 
{
  short m[3][3];
  long t[3];
} MATRIX;
typedef struct 
{
  long vx;
  long vy;
  long vz;
  long pad;
} VECTOR;
typedef struct 
{
  short vx;
  short vy;
  short vz;
  short pad;
} SVECTOR;
typedef struct 
{
  u_char r;
  u_char g;
  u_char b;
  u_char cd;
} CVECTOR;
typedef struct 
{
  short vx;
  short vy;
} DVECTOR;
typedef struct 
{
  SVECTOR v;
  VECTOR sxyz;
  DVECTOR sxy;
  CVECTOR rgb;
  short txuv;
  short pad;
  long chx;
  long chy;
} EVECTOR;
typedef struct 
{
  SVECTOR v;
  u_char uv[2];
  u_short pad;
  CVECTOR c;
  DVECTOR sxy;
  u_long sz;
} RVECTOR;
typedef struct 
{
  RVECTOR r01;
  RVECTOR r12;
  RVECTOR r20;
  RVECTOR *r0;
  RVECTOR *r1;
  RVECTOR *r2;
  u_long *rtn;
} CRVECTOR3;
typedef struct 
{
  u_long ndiv;
  u_long pih;
  u_long piv;
  u_short clut;
  u_short tpage;
  CVECTOR rgbc;
  u_long *ot;
  RVECTOR r0;
  RVECTOR r1;
  RVECTOR r2;
  CRVECTOR3 cr[5];
} DIVPOLYGON3;
typedef struct 
{
  RVECTOR r01;
  RVECTOR r02;
  RVECTOR r31;
  RVECTOR r32;
  RVECTOR rc;
  RVECTOR *r0;
  RVECTOR *r1;
  RVECTOR *r2;
  RVECTOR *r3;
  u_long *rtn;
} CRVECTOR4;
typedef struct 
{
  u_long ndiv;
  u_long pih;
  u_long piv;
  u_short clut;
  u_short tpage;
  CVECTOR rgbc;
  u_long *ot;
  RVECTOR r0;
  RVECTOR r1;
  RVECTOR r2;
  RVECTOR r3;
  CRVECTOR4 cr[5];
} DIVPOLYGON4;
typedef struct 
{
  short xy[3];
  short uv[2];
  short rgb[3];
} SPOL;
typedef struct 
{
  short sxy[4][2];
  short sz[4][2];
  short uv[4][2];
  short rgb[4][3];
  short code;
} POL4;
typedef struct 
{
  short sxy[3][2];
  short sz[3][2];
  short uv[3][2];
  short rgb[3][3];
  short code;
} POL3;
typedef struct 
{
  SVECTOR *v;
  SVECTOR *n;
  SVECTOR *u;
  CVECTOR *c;
  u_long len;
} TMESH;
typedef struct 
{
  SVECTOR *v;
  SVECTOR *n;
  SVECTOR *u;
  CVECTOR *c;
  u_long lenv;
  u_long lenh;
} QMESH;
extern void InitGeom();
extern MATRIX *MulMatrix0(MATRIX *m0, MATRIX *m1, MATRIX *m2);
extern MATRIX *MulRotMatrix0(MATRIX *m0, MATRIX *m1);
extern MATRIX *MulMatrix(MATRIX *m0, MATRIX *m1);
extern MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1);
extern MATRIX *MulRotMatrix(MATRIX *m0);
extern MATRIX *SetMulMatrix(MATRIX *m0, MATRIX *m1);
extern MATRIX *SetMulRotMatrix(MATRIX *m0);
extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v0, VECTOR *v1);
extern VECTOR *ApplyRotMatrix(SVECTOR *v0, VECTOR *v1);
extern VECTOR *ApplyRotMatrixLV(VECTOR *v0, VECTOR *v1);
extern VECTOR *ApplyMatrixLV(MATRIX *m, VECTOR *v0, VECTOR *v1);
extern SVECTOR *ApplyMatrixSV(MATRIX *m, SVECTOR *v0, SVECTOR *v1);
extern VECTOR *ApplyTransposeMatrixLV(MATRIX *m, VECTOR *v0, VECTOR *v1);
extern MATRIX *RotMatrix(SVECTOR *r, MATRIX *m);
extern MATRIX *RotMatrixYXZ(SVECTOR *r, MATRIX *m);
extern MATRIX *RotMatrixZYX(SVECTOR *r, MATRIX *m);
extern MATRIX *RotMatrixX(long r, MATRIX *m);
extern MATRIX *RotMatrixY(long r, MATRIX *m);
extern MATRIX *RotMatrixZ(long r, MATRIX *m);
extern MATRIX *RotMatrixC(SVECTOR *r, MATRIX *m);
extern MATRIX *TransMatrix(MATRIX *m, VECTOR *v);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *v);
extern MATRIX *ScaleMatrixL(MATRIX *m, VECTOR *v);
extern MATRIX *TransposeMatrix(MATRIX *m0, MATRIX *m1);
extern MATRIX *CompMatrix(MATRIX *m0, MATRIX *m1, MATRIX *m2);
extern MATRIX *CompMatrixLV(MATRIX *m0, MATRIX *m1, MATRIX *m2);
extern void MatrixNormal(MATRIX *m, MATRIX *n);
extern void MatrixNormal_0(MATRIX *m, MATRIX *n);
extern void MatrixNormal_1(MATRIX *m, MATRIX *n);
extern void MatrixNormal_2(MATRIX *m, MATRIX *n);
extern void SetRotMatrix(MATRIX *m);
extern void SetLightMatrix(MATRIX *m);
extern void SetColorMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern void PushMatrix();
extern void PopMatrix();
extern void ReadRotMatrix(MATRIX *m);
extern void ReadLightMatrix(MATRIX *m);
extern void ReadColorMatrix(MATRIX *m);
extern void SetRGBcd(CVECTOR *v);
extern void SetBackColor(long rbk, long gbk, long bbk);
extern void SetFarColor(long rfc, long gfc, long bfc);
extern void SetGeomOffset(long ofx, long ofy);
extern void SetGeomScreen(long h);
extern void ReadSZfifo3(long *sz0, long *sz1, long *sz2);
extern void ReadSZfifo4(long *szx, long *sz0, long *sz1, long *sz2);
extern void ReadSXSYfifo(long *sxy0, long *sxy1, long *sxy2);
extern void ReadRGBfifo(CVECTOR *v0, CVECTOR *v1, CVECTOR *v2);
extern void ReadGeomOffset(long *ofx, long *ofy);
extern long ReadGeomScreen();
extern void TransRot_32(VECTOR *v0, VECTOR *v1, long *flag);
extern long TransRotPers(SVECTOR *v0, long *sxy, long *p, long *flag);
extern long TransRotPers3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, long *sxy0, long *sxy1, long *sxy2, long *p, long *flag);
extern void pers_map(int abuf, SVECTOR **vertex, int tex[4][2], u_short *dtext);
extern void PhongLine(int istart_x, int iend_x, int p, int q, u_short **pixx, int fs, int ft, int i4, int det);
extern long RotTransPers(SVECTOR *v0, long *sxy, long *p, long *flag);
extern long RotTransPers3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, long *sxy0, long *sxy1, long *sxy2, long *p, long *flag);
extern void RotTrans(SVECTOR *v0, VECTOR *v1, long *flag);
extern void RotTransSV(SVECTOR *v0, SVECTOR *v1, long *flag);
extern void LocalLight(SVECTOR *v0, VECTOR *v1);
extern void LightColor(VECTOR *v0, VECTOR *v1);
extern void DpqColorLight(VECTOR *v0, CVECTOR *v1, long p, CVECTOR *v2);
extern void DpqColor(CVECTOR *v0, long p, CVECTOR *v1);
extern void DpqColor3(CVECTOR *v0, CVECTOR *v1, CVECTOR *v2, long p, CVECTOR *v3, CVECTOR *v4, CVECTOR *v5);
extern void Intpl(VECTOR *v0, long p, CVECTOR *v1);
extern VECTOR *Square12(VECTOR *v0, VECTOR *v1);
extern VECTOR *Square0(VECTOR *v0, VECTOR *v1);
extern VECTOR *SquareSL12(SVECTOR *v0, VECTOR *v1);
extern VECTOR *SquareSL0(SVECTOR *v0, VECTOR *v1);
extern SVECTOR *SquareSS12(SVECTOR *v0, SVECTOR *v1);
extern SVECTOR *SquareSS0(SVECTOR *v0, SVECTOR *v1);
extern void NormalColor(SVECTOR *v0, CVECTOR *v1);
extern void NormalColor3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *v3, CVECTOR *v4, CVECTOR *v5);
extern void NormalColorDpq(SVECTOR *v0, CVECTOR *v1, long p, CVECTOR *v2);
extern void NormalColorDpq3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *v3, long p, CVECTOR *v4, CVECTOR *v5, CVECTOR *v6);
extern void NormalColorCol(SVECTOR *v0, CVECTOR *v1, CVECTOR *v2);
extern void NormalColorCol3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *v3, CVECTOR *v4, CVECTOR *v5, CVECTOR *v6);
extern void ColorDpq(VECTOR *v0, CVECTOR *v1, long p, CVECTOR *v2);
extern void ColorCol(VECTOR *v0, CVECTOR *v1, CVECTOR *v2);
extern long NormalClip(long sxy0, long sxy1, long sxy2);
extern long AverageZ3(long sz0, long sz1, long sz2);
extern long AverageZ4(long sz0, long sz1, long sz2, long sz3);
extern void OuterProduct12(VECTOR *v0, VECTOR *v1, VECTOR *v2);
extern void OuterProduct0(VECTOR *v0, VECTOR *v1, VECTOR *v2);
extern long Lzc(long data);
extern long RotTransPers4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, long *sxy0, long *sxy1, long *sxy2, long *sxy3, long *p, long *flag);
extern void RotTransPersN(SVECTOR *v0, DVECTOR *v1, u_short *sz, u_short *p, u_short *flag, long n);
extern void RotTransPers3N(SVECTOR *v0, DVECTOR *v1, u_short *sz, u_short *flag, long n);
extern void RotMeshH(short *Yheight, DVECTOR *Vo, u_short *sz, u_short *flag, short Xoffset, short Zoffset, short m, short n, DVECTOR *base);
extern long RotAverage3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, long *sxy0, long *sxy1, long *sxy2, long *p, long *flag);
extern long RotAverage4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, long *sxy0, long *sxy1, long *sxy2, long *sxy3, long *p, long *flag);
extern long RotNclip3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, long *sxy0, long *sxy1, long *sxy2, long *p, long *otz, long *flag);
extern long RotNclip4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, long *sxy0, long *sxy1, long *sxy2, long *sxy3, long *p, long *otz, long *flag);
extern long RotAverageNclip3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, long *sxy0, long *sxy1, long *sxy2, long *p, long *otz, long *flag);
extern long RotAverageNclip4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, long *sxy0, long *sxy1, long *sxy2, long *sxy3, long *p, long *otz, long *flag);
extern long RotColorDpq(SVECTOR *v0, SVECTOR *v1, CVECTOR *v2, long *sxy, CVECTOR *v3, long *flag);
extern long RotColorDpq3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, SVECTOR *v4, SVECTOR *v5, CVECTOR *v6, long *sxy0, long *sxy1, long *sxy2, CVECTOR *v7, CVECTOR *v8, CVECTOR *v9, long *flag);
extern long RotAverageNclipColorDpq3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, SVECTOR *v4, SVECTOR *v5, CVECTOR *v6, long *sxy0, long *sxy1, long *sxy2, CVECTOR *v7, CVECTOR *v8, CVECTOR *v9, long *otz, long *flag);
extern long RotAverageNclipColorCol3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, SVECTOR *v4, SVECTOR *v5, CVECTOR *v6, long *sxy0, long *sxy1, long *sxy2, CVECTOR *v7, CVECTOR *v8, CVECTOR *v9, long *otz, long *flag);
extern long RotColorMatDpq(SVECTOR *v0, SVECTOR *v1, CVECTOR *v2, long *sxy, CVECTOR *v3, long matc, long flag);
extern void ColorMatDpq(SVECTOR *v0, CVECTOR *v1, long p, CVECTOR *v2, long matc);
extern void ColorMatCol(SVECTOR *v0, CVECTOR *v1, CVECTOR *v2, long matc);
extern void LoadAverage12(VECTOR *v0, VECTOR *v1, long p0, long p1, VECTOR *v2);
extern void LoadAverageShort12(SVECTOR *v0, SVECTOR *v1, long p0, long p1, SVECTOR *v2);
extern void LoadAverage0(VECTOR *v0, VECTOR *v1, long p0, long p1, VECTOR *v2);
extern void LoadAverageShort0(SVECTOR *v0, SVECTOR *v1, long p0, long p1, SVECTOR *v2);
extern void LoadAverageByte(u_char *v0, u_char *v1, long p0, long p1, u_char *v2);
extern void LoadAverageCol(u_char *v0, u_char *v1, long p0, long p1, u_char *v2);
extern long VectorNormal(VECTOR *v0, VECTOR *v1);
extern long VectorNormalS(VECTOR *v0, SVECTOR *v1);
extern long VectorNormalSS(SVECTOR *v0, SVECTOR *v1);
extern long SquareRoot0(long a);
extern long SquareRoot12(long a);
extern void InvSquareRoot(long a, long *b, long *c);
extern void gteMIMefunc(SVECTOR *otp, SVECTOR *dfp, long n, long p);
extern void SetFogFar(long a, long h);
extern void SetFogNear(long a, long h);
extern void SetFogNearFar(long a, long b, long h);
extern void SubPol4(POL4 *p, SPOL *sp, int ndiv);
extern void SubPol3(POL3 *p, SPOL *sp, int ndiv);
extern int rcos(int a);
extern int rsin(int a);
extern int ccos(int a);
extern int csin(int a);
extern int cln(int a);
extern int csqrt(int a);
extern int catan(int a);
extern long ratan2(long y, long x);
extern void RotPMD_F3(long *pa, u_long *ot, int otlen, int id, int backc);
extern void RotPMD_G3(long *pa, u_long *ot, int otlen, int id, int backc);
extern void RotPMD_FT3(long *pa, u_long *ot, int otlen, int id, int backc);
extern void RotPMD_GT3(long *pa, u_long *ot, int otlen, int id, int backc);
extern void RotPMD_F4(long *pa, u_long *ot, int otlen, int id, int backc);
extern void RotPMD_G4(long *pa, u_long *ot, int otlen, int id, int backc);
extern void RotPMD_FT4(long *pa, u_long *ot, int otlen, int id, int backc);
extern void RotPMD_GT4(long *pa, u_long *ot, int otlen, int id, int backc);
extern void RotPMD_SV_F3(long *pa, long *va, u_long *ot, int otlen, int id, int backc);
extern void RotPMD_SV_G3(long *pa, long *va, u_long *ot, int otlen, int id, int backc);
extern void RotPMD_SV_FT3(long *pa, long *va, u_long *ot, int otlen, int id, int backc);
extern void RotPMD_SV_GT3(long *pa, long *va, u_long *ot, int otlen, int id, int backc);
extern void RotPMD_SV_F4(long *pa, long *va, u_long *ot, int otlen, int id, int backc);
extern void RotPMD_SV_G4(long *pa, long *va, u_long *ot, int otlen, int id, int backc);
extern void RotPMD_SV_FT4(long *pa, long *va, u_long *ot, int otlen, int id, int backc);
extern void RotPMD_SV_GT4(long *pa, long *va, u_long *ot, int otlen, int id, int backc);
extern void InitClip(EVECTOR *evbfad, long hw, long vw, long h, long near, long far);
extern long Clip3F(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, EVECTOR **evmx);
extern long Clip3FP(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, EVECTOR **evmx);
extern long Clip4F(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, EVECTOR **evmx);
extern long Clip4FP(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, EVECTOR **evmx);
extern long Clip3FT(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, short *uv0, short *uv1, short *uv2, EVECTOR **evmx);
extern long Clip3FTP(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, short *uv0, short *uv1, short *uv2, EVECTOR **evmx);
extern long Clip4FT(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, short *uv0, short *uv1, short *uv2, short *uv3, EVECTOR **evmx);
extern long Clip4FTP(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, short *uv0, short *uv1, short *uv2, short *uv3, EVECTOR **evmx);
extern long Clip3G(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *rgb0, CVECTOR *rgb1, CVECTOR *rgb2, EVECTOR **evmx);
extern long Clip3GP(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *rgb0, CVECTOR *rgb1, CVECTOR *rgb2, EVECTOR **evmx);
extern long Clip4G(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, CVECTOR *rgb0, CVECTOR *rgb1, CVECTOR *rgb2, CVECTOR *rgb3, EVECTOR **evmx);
extern long Clip4GP(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, CVECTOR *rgb0, CVECTOR *rgb1, CVECTOR *rgb2, CVECTOR *rgb3, EVECTOR **evmx);
extern long Clip3GT(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, short *uv0, short *uv1, short *uv2, CVECTOR *rgb0, CVECTOR *rgb1, CVECTOR *rgb2, EVECTOR **evmx);
extern long Clip3GTP(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, short *uv0, short *uv1, short *uv2, CVECTOR *rgb0, CVECTOR *rgb1, CVECTOR *rgb2, EVECTOR **evmx);
extern long Clip4GT(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, short *uv0, short *uv1, short *uv2, short *uv3, CVECTOR *rgb0, CVECTOR *rgb1, CVECTOR *rgb2, CVECTOR *rgb3, EVECTOR **evmx);
extern long Clip4GTP(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, short *uv0, short *uv1, short *uv2, short *uv3, CVECTOR *rgb0, CVECTOR *rgb1, CVECTOR *rgb2, CVECTOR *rgb3, EVECTOR **evmx);
extern void RotTransPers_nom(SVECTOR *v0);
extern void RotTransPers3_nom(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2);
extern void RotTransPers4_nom(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3);
extern void RotTrans_nom(SVECTOR *v0);
extern void RotAverage3_nom(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2);
extern void RotNclip3_nom(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2);
extern void RotAverageNclip3_nom(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2);
extern void RotAverageNclipColorDpq3_nom(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, SVECTOR *v4, SVECTOR *v5, CVECTOR *v6);
extern void RotAverageNclipColorCol3_nom(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, SVECTOR *v4, SVECTOR *v5, CVECTOR *v6);
extern void RotColorDpq_nom(SVECTOR *v0, SVECTOR *v1, CVECTOR *v2);
extern long RotColorDpq3_nom(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, SVECTOR *v4, SVECTOR *v5, CVECTOR *v6);
extern void NormalColor_nom(SVECTOR *v0);
extern void NormalColor3_nom(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2);
extern void NormalColorDpq_nom(SVECTOR *v0, CVECTOR *v1, long p);
extern void NormalColorDpq3_nom(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *v3, long p);
extern void NormalColorCol_nom(SVECTOR *v0, CVECTOR *v1);
extern void NormalColorCol3_nom(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *v3);
extern void RotSMD_F3(long *pa, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotSMD_G3(long *pa, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotSMD_FT3(long *pa, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotSMD_GT3(long *pa, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotSMD_F4(long *pa, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotSMD_G4(long *pa, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotSMD_FT4(long *pa, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotSMD_GT4(long *pa, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotSMD_SV_F3(long *pa, long *va, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotSMD_SV_G3(long *pa, long *va, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotSMD_SV_FT3(long *pa, long *va, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotSMD_SV_GT3(long *pa, long *va, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotSMD_SV_F4(long *pa, long *va, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotSMD_SV_G4(long *pa, long *va, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotSMD_SV_FT4(long *pa, long *va, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotSMD_SV_GT4(long *pa, long *va, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotRMD_F3(long *pa, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotRMD_G3(long *pa, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotRMD_FT3(long *pa, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotRMD_GT3(long *pa, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotRMD_F4(long *pa, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotRMD_G4(long *pa, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotRMD_FT4(long *pa, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotRMD_GT4(long *pa, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotRMD_SV_F3(long *pa, long *va, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotRMD_SV_G3(long *pa, long *va, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotRMD_SV_FT3(long *pa, long *va, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotRMD_SV_GT3(long *pa, long *va, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotRMD_SV_F4(long *pa, long *va, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotRMD_SV_G4(long *pa, long *va, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotRMD_SV_FT4(long *pa, long *va, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern void RotRMD_SV_GT4(long *pa, long *va, u_long *ot, int otlen, int id, int sclip, int hclip, int vclip, int nclipmode);
extern long p2otz(long p, long projection);
extern long otz2p(long otz, long projection);
extern int (*GPU_printf)();
typedef struct 
{
  short x;
  short y;
  short w;
  short h;
} RECT;
typedef struct 
{
  int x;
  int y;
  int w;
  int h;
} RECT32;
typedef struct 
{
  u_long tag;
  u_long code[15];
} DR_ENV;
typedef struct 
{
  RECT clip;
  short ofs[2];
  RECT tw;
  u_short tpage;
  u_char dtd;
  u_char dfe;
  u_char isbg;
  u_char r0;
  u_char g0;
  u_char b0;
  DR_ENV dr_env;
} DRAWENV;
typedef struct 
{
  RECT disp;
  RECT screen;
  u_char isinter;
  u_char isrgb24;
  u_char pad0;
  u_char pad1;
} DISPENV;
typedef struct 
{
  unsigned addr : 24;
  unsigned len : 8;
  u_char r0;
  u_char g0;
  u_char b0;
  u_char code;
} P_TAG;
typedef struct 
{
  u_char r0;
  u_char g0;
  u_char b0;
  u_char code;
} P_CODE;
typedef struct 
{
  u_long tag;
  u_char r0;
  u_char g0;
  u_char b0;
  u_char code;
  short x0;
  short y0;
  short x1;
  short y1;
  short x2;
  short y2;
} POLY_F3;
typedef struct 
{
  u_long tag;
  u_char r0;
  u_char g0;
  u_char b0;
  u_char code;
  short x0;
  short y0;
  short x1;
  short y1;
  short x2;
  short y2;
  short x3;
  short y3;
} POLY_F4;
typedef struct 
{
  u_long tag;
  u_char r0;
  u_char g0;
  u_char b0;
  u_char code;
  short x0;
  short y0;
  u_char u0;
  u_char v0;
  u_short clut;
  short x1;
  short y1;
  u_char u1;
  u_char v1;
  u_short tpage;
  short x2;
  short y2;
  u_char u2;
  u_char v2;
  u_short pad1;
} POLY_FT3;
typedef struct 
{
  u_long tag;
  u_char r0;
  u_char g0;
  u_char b0;
  u_char code;
  short x0;
  short y0;
  u_char u0;
  u_char v0;
  u_short clut;
  short x1;
  short y1;
  u_char u1;
  u_char v1;
  u_short tpage;
  short x2;
  short y2;
  u_char u2;
  u_char v2;
  u_short pad1;
  short x3;
  short y3;
  u_char u3;
  u_char v3;
  u_short pad2;
} POLY_FT4;
typedef struct 
{
  u_long tag;
  u_char r0;
  u_char g0;
  u_char b0;
  u_char code;
  short x0;
  short y0;
  u_char r1;
  u_char g1;
  u_char b1;
  u_char pad1;
  short x1;
  short y1;
  u_char r2;
  u_char g2;
  u_char b2;
  u_char pad2;
  short x2;
  short y2;
} POLY_G3;
typedef struct 
{
  u_long tag;
  u_char r0;
  u_char g0;
  u_char b0;
  u_char code;
  short x0;
  short y0;
  u_char r1;
  u_char g1;
  u_char b1;
  u_char pad1;
  short x1;
  short y1;
  u_char r2;
  u_char g2;
  u_char b2;
  u_char pad2;
  short x2;
  short y2;
  u_char r3;
  u_char g3;
  u_char b3;
  u_char pad3;
  short x3;
  short y3;
} POLY_G4;
typedef struct 
{
  u_long tag;
  u_char r0;
  u_char g0;
  u_char b0;
  u_char code;
  short x0;
  short y0;
  u_char u0;
  u_char v0;
  u_short clut;
  u_char r1;
  u_char g1;
  u_char b1;
  u_char p1;
  short x1;
  short y1;
  u_char u1;
  u_char v1;
  u_short tpage;
  u_char r2;
  u_char g2;
  u_char b2;
  u_char p2;
  short x2;
  short y2;
  u_char u2;
  u_char v2;
  u_short pad2;
} POLY_GT3;
typedef struct 
{
  u_long tag;
  u_char r0;
  u_char g0;
  u_char b0;
  u_char code;
  short x0;
  short y0;
  u_char u0;
  u_char v0;
  u_short clut;
  u_char r1;
  u_char g1;
  u_char b1;
  u_char p1;
  short x1;
  short y1;
  u_char u1;
  u_char v1;
  u_short tpage;
  u_char r2;
  u_char g2;
  u_char b2;
  u_char p2;
  short x2;
  short y2;
  u_char u2;
  u_char v2;
  u_short pad2;
  u_char r3;
  u_char g3;
  u_char b3;
  u_char p3;
  short x3;
  short y3;
  u_char u3;
  u_char v3;
  u_short pad3;
} POLY_GT4;
typedef struct 
{
  u_long tag;
  u_char r0;
  u_char g0;
  u_char b0;
  u_char code;
  short x0;
  short y0;
  short x1;
  short y1;
} LINE_F2;
typedef struct 
{
  u_long tag;
  u_char r0;
  u_char g0;
  u_char b0;
  u_char code;
  short x0;
  short y0;
  u_char r1;
  u_char g1;
  u_char b1;
  u_char p1;
  short x1;
  short y1;
} LINE_G2;
typedef struct 
{
  u_long tag;
  u_char r0;
  u_char g0;
  u_char b0;
  u_char code;
  short x0;
  short y0;
  short x1;
  short y1;
  short x2;
  short y2;
  u_long pad;
} LINE_F3;
typedef struct 
{
  u_long tag;
  u_char r0;
  u_char g0;
  u_char b0;
  u_char code;
  short x0;
  short y0;
  u_char r1;
  u_char g1;
  u_char b1;
  u_char p1;
  short x1;
  short y1;
  u_char r2;
  u_char g2;
  u_char b2;
  u_char p2;
  short x2;
  short y2;
  u_long pad;
} LINE_G3;
typedef struct 
{
  u_long tag;
  u_char r0;
  u_char g0;
  u_char b0;
  u_char code;
  short x0;
  short y0;
  short x1;
  short y1;
  short x2;
  short y2;
  short x3;
  short y3;
  u_long pad;
} LINE_F4;
typedef struct 
{
  u_long tag;
  u_char r0;
  u_char g0;
  u_char b0;
  u_char code;
  short x0;
  short y0;
  u_char r1;
  u_char g1;
  u_char b1;
  u_char p1;
  short x1;
  short y1;
  u_char r2;
  u_char g2;
  u_char b2;
  u_char p2;
  short x2;
  short y2;
  u_char r3;
  u_char g3;
  u_char b3;
  u_char p3;
  short x3;
  short y3;
  u_long pad;
} LINE_G4;
typedef struct 
{
  u_long tag;
  u_char r0;
  u_char g0;
  u_char b0;
  u_char code;
  short x0;
  short y0;
  u_char u0;
  u_char v0;
  u_short clut;
  short w;
  short h;
} SPRT;
typedef struct 
{
  u_long tag;
  u_char r0;
  u_char g0;
  u_char b0;
  u_char code;
  short x0;
  short y0;
  u_char u0;
  u_char v0;
  u_short clut;
} SPRT_16;
typedef struct 
{
  u_long tag;
  u_char r0;
  u_char g0;
  u_char b0;
  u_char code;
  short x0;
  short y0;
  u_char u0;
  u_char v0;
  u_short clut;
} SPRT_8;
typedef struct 
{
  u_long tag;
  u_char r0;
  u_char g0;
  u_char b0;
  u_char code;
  short x0;
  short y0;
  short w;
  short h;
} TILE;
typedef struct 
{
  u_long tag;
  u_char r0;
  u_char g0;
  u_char b0;
  u_char code;
  short x0;
  short y0;
} TILE_16;
typedef struct 
{
  u_long tag;
  u_char r0;
  u_char g0;
  u_char b0;
  u_char code;
  short x0;
  short y0;
} TILE_8;
typedef struct 
{
  u_long tag;
  u_char r0;
  u_char g0;
  u_char b0;
  u_char code;
  short x0;
  short y0;
} TILE_1;
typedef struct 
{
  u_long tag;
  u_long code[2];
} DR_MODE;
typedef struct 
{
  u_long tag;
  u_long code[2];
} DR_TWIN;
typedef struct 
{
  u_long tag;
  u_long code[2];
} DR_AREA;
typedef struct 
{
  u_long tag;
  u_long code[2];
} DR_OFFSET;
typedef struct 
{
  u_long tag;
  u_long code[5];
} DR_MOVE;
typedef struct 
{
  u_long tag;
  u_long code[3];
  u_long p[13];
} DR_LOAD;
typedef struct 
{
  u_long tag;
  u_long code[1];
} DR_TPAGE;
typedef struct 
{
  u_long id;
  u_char r0;
  u_char g0;
  u_char b0;
  u_char p0;
  u_char r1;
  u_char g1;
  u_char b1;
  u_char p1;
  u_char r2;
  u_char g2;
  u_char b2;
  u_char p2;
  u_char r3;
  u_char g3;
  u_char b3;
  u_char p3;
  u_short tpage;
  u_short clut;
  u_char u0;
  u_char v0;
  u_char u1;
  u_char v1;
  u_char u2;
  u_char v2;
  u_char u3;
  u_char v3;
  SVECTOR x0;
  SVECTOR x1;
  SVECTOR x2;
  SVECTOR x3;
  SVECTOR n0;
  SVECTOR n1;
  SVECTOR n2;
  SVECTOR n3;
  SVECTOR *v_ofs;
  SVECTOR *n_ofs;
  u_short vert0;
  u_short vert1;
  u_short vert2;
  u_short vert3;
  u_short norm0;
  u_short norm1;
  u_short norm2;
  u_short norm3;
} TMD_PRIM;
typedef struct 
{
  u_long mode;
  RECT *crect;
  u_long *caddr;
  RECT *prect;
  u_long *paddr;
} TIM_IMAGE;
extern int FntPrint();
extern int KanjiFntPrint();
extern DISPENV *GetDispEnv(DISPENV *env);
extern DISPENV *PutDispEnv(DISPENV *env);
extern DISPENV *SetDefDispEnv(DISPENV *env, int x, int y, int w, int h);
extern DRAWENV *GetDrawEnv(DRAWENV *env);
extern DRAWENV *PutDrawEnv(DRAWENV *env);
extern DRAWENV *SetDefDrawEnv(DRAWENV *env, int x, int y, int w, int h);
extern TIM_IMAGE *ReadTIM(TIM_IMAGE *timimg);
extern TMD_PRIM *ReadTMD(TMD_PRIM *tmdprim);
extern int CheckPrim(char *s, u_long *p);
extern int ClearImage(RECT *rect, u_char r, u_char g, u_char b);
extern int ClearImage2(RECT *rect, u_char r, u_char g, u_char b);
extern int DrawSync(int mode);
extern int FntOpen(int x, int y, int w, int h, int isbg, int n);
extern int GetGraphDebug(void);
extern int GetTimSize(u_char *sjis);
extern int IsEndPrim(void *p);
extern int KanjiFntOpen(int x, int y, int w, int h, int dx, int dy, int cx, int cy, int isbg, int n);
extern void KanjiFntClose(void);
extern int Krom2Tim(u_char *sjis, u_long *taddr, int dx, int dy, int cdx, int cdy, u_int fg, u_int bg);
extern int LoadImage(RECT *rect, u_long *p);
extern int MargePrim(void *p0, void *p1);
extern int MoveImage(RECT *rect, int x, int y);
extern int OpenTIM(u_long *addr);
extern int OpenTMD(u_long *tmd, int obj_no);
extern int ResetGraph(int mode);
extern int SetGraphDebug(int level);
extern int StoreImage(RECT *rect, u_long *p);
extern u_long *ClearOTag(u_long *ot, int n);
extern u_long *ClearOTagR(u_long *ot, int n);
extern u_long *FntFlush(int id);
extern u_long *KanjiFntFlush(int id);
extern u_long DrawSyncCallback(void (*func)());
extern u_short GetClut(int x, int y);
extern u_short GetTPage(int tp, int abr, int x, int y);
extern u_short LoadClut(u_long *clut, int x, int y);
extern u_short LoadClut2(u_long *clut, int x, int y);
extern u_short LoadTPage(u_long *pix, int tp, int abr, int x, int y, int w, int h);
extern void *NextPrim(void *p);
extern void AddPrim(void *ot, void *p);
extern void AddPrims(void *ot, void *p0, void *p1);
extern void CatPrim(void *p0, void *p1);
extern void DrawOTag(u_long *p);
extern void DrawOTagIO(u_long *p);
extern void DrawOTagEnv(u_long *p, DRAWENV *env);
extern void DrawPrim(void *p);
extern void DumpClut(u_short clut);
extern void DumpDispEnv(DISPENV *env);
extern void DumpDrawEnv(DRAWENV *env);
extern void DumpOTag(u_long *p);
extern void DumpTPage(u_short tpage);
extern void FntLoad(int tx, int ty);
extern void SetDispMask(int mask);
extern void SetDrawArea(DR_AREA *p, RECT *r);
extern void SetDrawEnv(DR_ENV *dr_env, DRAWENV *env);
extern void SetDrawLoad(DR_LOAD *p, RECT *rect);
extern void SetDrawMode(DR_MODE *p, int dfe, int dtd, int tpage, RECT *tw);
extern void SetDrawTPage(DR_TPAGE *p, int dfe, int dtd, int tpage);
extern void SetDrawMove(DR_MOVE *p, RECT *rect, int x, int y);
extern void SetDrawOffset(DR_OFFSET *p, u_short *ofs);
extern void SetDumpFnt(int id);
extern void SetLineF2(LINE_F2 *p);
extern void SetLineF3(LINE_F3 *p);
extern void SetLineF4(LINE_F4 *p);
extern void SetLineG2(LINE_G2 *p);
extern void SetLineG3(LINE_G3 *p);
extern void SetLineG4(LINE_G4 *p);
extern void SetPolyF3(POLY_F3 *p);
extern void SetPolyF4(POLY_F4 *p);
extern void SetPolyFT3(POLY_FT3 *p);
extern void SetPolyFT4(POLY_FT4 *p);
extern void SetPolyG3(POLY_G3 *p);
extern void SetPolyG4(POLY_G4 *p);
extern void SetPolyGT3(POLY_GT3 *p);
extern void SetPolyGT4(POLY_GT4 *p);
extern void SetSemiTrans(void *p, int abe);
extern void SetShadeTex(void *p, int tge);
extern void SetSprt(SPRT *p);
extern void SetSprt16(SPRT_16 *p);
extern void SetSprt8(SPRT_8 *p);
extern void SetTexWindow(DR_TWIN *p, RECT *tw);
extern void SetTile(TILE *p);
extern void SetTile1(TILE_1 *p);
extern void SetTile16(TILE_16 *p);
extern void SetTile8(TILE_8 *p);
extern void TermPrim(void *p);
extern u_long *BreakDraw(void);
extern void ContinueDraw(u_long *insaddr, u_long *contaddr);
extern int IsIdleGPU(int max_count);
extern int GetODE(void);
typedef struct 
{
  short left;
  short right;
} SpuVolume;
typedef struct 
{
  unsigned long voice;
  unsigned long mask;
  SpuVolume volume;
  SpuVolume volmode;
  SpuVolume volumex;
  unsigned short pitch;
  unsigned short note;
  unsigned short sample_note;
  short envx;
  unsigned long addr;
  unsigned long loop_addr;
  long a_mode;
  long s_mode;
  long r_mode;
  unsigned short ar;
  unsigned short dr;
  unsigned short sr;
  unsigned short rr;
  unsigned short sl;
  unsigned short adsr1;
  unsigned short adsr2;
} SpuVoiceAttr;
typedef struct 
{
  unsigned long mask;
  long mode;
  SpuVolume depth;
  long delay;
  long feedback;
} SpuReverbAttr;
typedef struct 
{
  short cd_left[0x200];
  short cd_right[0x200];
  short voice1[0x200];
  short voice3[0x200];
} SpuDecodedData;
typedef SpuDecodedData SpuDecodeData;
typedef struct 
{
  SpuVolume volume;
  long reverb;
  long mix;
} SpuExtAttr;
typedef struct 
{
  unsigned long mask;
  SpuVolume mvol;
  SpuVolume mvolmode;
  SpuVolume mvolx;
  SpuExtAttr cd;
  SpuExtAttr ext;
} SpuCommonAttr;
typedef void (*SpuIRQCallbackProc)(void);
typedef void (*SpuTransferCallbackProc)(void);
typedef struct 
{
  unsigned long mask;
  unsigned long queueing;
} SpuEnv;
extern void SpuInit(void);
extern void SpuInitHot(void);
extern void SpuStart(void);
extern void SpuQuit(void);
extern long SpuSetMute(long on_off);
extern long SpuGetMute(void);
extern void SpuSetEnv(SpuEnv *env);
extern long SpuSetNoiseClock(long n_clock);
extern long SpuGetNoiseClock(void);
extern unsigned long SpuSetNoiseVoice(long on_off, unsigned long voice_bit);
extern unsigned long SpuGetNoiseVoice(void);
extern long SpuSetReverb(long on_off);
extern long SpuGetReverb(void);
extern long SpuSetReverbModeParam(SpuReverbAttr *attr);
extern void SpuGetReverbModeParam(SpuReverbAttr *attr);
extern long SpuSetReverbDepth(SpuReverbAttr *attr);
extern long SpuReserveReverbWorkArea(long on_off);
extern long SpuIsReverbWorkAreaReserved(long on_off);
extern unsigned long SpuSetReverbVoice(long on_off, unsigned long voice_bit);
extern unsigned long SpuGetReverbVoice(void);
extern long SpuClearReverbWorkArea(long mode);
extern unsigned long SpuWrite(unsigned char *addr, unsigned long size);
extern unsigned long SpuWrite0(unsigned long size);
extern unsigned long SpuRead(unsigned char *addr, unsigned long size);
extern long SpuSetTransferMode(long mode);
extern long SpuGetTransferMode(void);
extern unsigned long SpuSetTransferStartAddr(unsigned long addr);
extern unsigned long SpuGetTransferStartAddr(void);
extern unsigned long SpuWritePartly(unsigned char *addr, unsigned long size);
extern long SpuIsTransferCompleted(long flag);
extern SpuTransferCallbackProc SpuSetTransferCallback(SpuTransferCallbackProc func);
extern long SpuReadDecodedData(SpuDecodedData *d_data, long flag);
extern long SpuSetIRQ(long on_off);
extern long SpuGetIRQ(void);
extern unsigned long SpuSetIRQAddr(unsigned long);
extern unsigned long SpuGetIRQAddr(void);
extern SpuIRQCallbackProc SpuSetIRQCallback(SpuIRQCallbackProc);
extern void SpuSetVoiceAttr(SpuVoiceAttr *arg);
extern void SpuGetVoiceAttr(SpuVoiceAttr *arg);
extern void SpuSetKey(long on_off, unsigned long voice_bit);
extern void SpuSetKeyOnWithAttr(SpuVoiceAttr *attr);
extern long SpuGetKeyStatus(unsigned long voice_bit);
extern void SpuGetAllKeysStatus(char *status);
extern unsigned long SpuFlush(unsigned long ev);
extern unsigned long SpuSetPitchLFOVoice(long on_off, unsigned long voice_bit);
extern unsigned long SpuGetPitchLFOVoice(void);
extern void SpuSetCommonAttr(SpuCommonAttr *attr);
extern void SpuGetCommonAttr(SpuCommonAttr *attr);
extern long SpuInitMalloc(long num, char *top);
extern long SpuMalloc(long size);
extern long SpuMallocWithStartAddr(unsigned long addr, long size);
extern void SpuFree(unsigned long addr);
extern long SpuRGetAllKeysStatus(long min_, long max_, char *status);
extern long SpuRSetVoiceAttr(long min_, long max_, SpuVoiceAttr *arg);
extern void SpuNSetVoiceAttr(int vNum, SpuVoiceAttr *arg);
extern void SpuNGetVoiceAttr(int vNum, SpuVoiceAttr *arg);
extern void SpuSetVoiceVolume(int vNum, short volL, short volR);
extern void SpuSetVoiceVolumeAttr(int vNum, short volL, short volR, short volModeL, short volModeR);
extern void SpuSetVoicePitch(int vNum, unsigned short pitch);
extern void SpuSetVoiceNote(int vNum, unsigned short note);
extern void SpuSetVoiceSampleNote(int vNum, unsigned short sampleNote);
extern void SpuSetVoiceStartAddr(int vNum, unsigned long startAddr);
extern void SpuSetVoiceLoopStartAddr(int vNum, unsigned long lsa);
extern void SpuSetVoiceAR(int vNum, unsigned short AR);
extern void SpuSetVoiceDR(int vNum, unsigned short DR);
extern void SpuSetVoiceSR(int vNum, unsigned short SR);
extern void SpuSetVoiceRR(int vNum, unsigned short RR);
extern void SpuSetVoiceSL(int vNum, unsigned short SL);
extern void SpuSetVoiceARAttr(int vNum, unsigned short AR, long ARmode);
extern void SpuSetVoiceSRAttr(int vNum, unsigned short SR, long SRmode);
extern void SpuSetVoiceRRAttr(int vNum, unsigned short RR, long RRmode);
extern void SpuSetVoiceADSR(int vNum, unsigned short AR, unsigned short DR, unsigned short SR, unsigned short RR, unsigned short SL);
extern void SpuSetVoiceADSRAttr(int vNum, unsigned short AR, unsigned short DR, unsigned short SR, unsigned short RR, unsigned short SL, long ARmode, long SRmode, long RRmode);
extern void SpuGetVoiceVolume(int vNum, short *volL, short *volR);
extern void SpuGetVoiceVolumeAttr(int vNum, short *volL, short *volR, short *volModeL, short *volModeR);
extern void SpuGetVoiceVolumeX(int vNum, short *volXL, short *volXR);
extern void SpuGetVoicePitch(int vNum, unsigned short *pitch);
extern void SpuGetVoiceNote(int vNum, unsigned short *note);
extern void SpuGetVoiceSampleNote(int vNum, unsigned short *sampleNote);
extern void SpuGetVoiceEnvelope(int vNum, short *envx);
extern void SpuGetVoiceStartAddr(int vNum, unsigned long *startAddr);
extern void SpuGetVoiceLoopStartAddr(int vNum, unsigned long *loopStartAddr);
extern void SpuGetVoiceAR(int vNum, unsigned short *AR);
extern void SpuGetVoiceDR(int vNum, unsigned short *DR);
extern void SpuGetVoiceSR(int vNum, unsigned short *SR);
extern void SpuGetVoiceRR(int vNum, unsigned short *RR);
extern void SpuGetVoiceSL(int vNum, unsigned short *SL);
extern void SpuGetVoiceARAttr(int vNum, unsigned short *AR, long *ARmode);
extern void SpuGetVoiceSRAttr(int vNum, unsigned short *SR, long *SRmode);
extern void SpuGetVoiceRRAttr(int vNum, unsigned short *RR, long *RRmode);
extern void SpuGetVoiceADSR(int vNum, unsigned short *AR, unsigned short *DR, unsigned short *SR, unsigned short *RR, unsigned short *SL);
extern void SpuGetVoiceADSRAttr(int vNum, unsigned short *AR, unsigned short *DR, unsigned short *SR, unsigned short *RR, unsigned short *SL, long *ARmode, long *SRmode, long *RRmode);
extern void SpuGetVoiceEnvelopeAttr(int vNum, long *keyStat, short *envx);
extern void SpuSetCommonMasterVolume(short mvol_left, short mvol_right);
extern void SpuSetCommonMasterVolumeAttr(short mvol_left, short mvol_right, short mvolmode_left, short mvolmode_right);
extern void SpuSetCommonCDMix(long cd_mix);
extern void SpuSetCommonCDVolume(short cd_left, short cd_right);
extern void SpuSetCommonCDReverb(long cd_reverb);
extern void SpuGetCommonMasterVolume(short *mvol_left, short *mvol_right);
extern void SpuGetCommonMasterVolumeX(short *mvolx_left, short *mvolx_right);
extern void SpuGetCommonMasterVolumeAttr(short *mvol_left, short *mvol_right, short *mvolmode_left, short *mvolmode_right);
extern void SpuGetCommonCDMix(long *cd_mix);
extern void SpuGetCommonCDVolume(short *cd_left, short *cd_right);
extern void SpuGetCommonCDReverb(long *cd_reverb);
extern long SpuSetReverbModeType(long mode);
extern void SpuSetReverbModeDepth(short depth_left, short depth_right);
extern void SpuSetReverbModeDelayTime(long delay);
extern void SpuSetReverbModeFeedback(long feedback);
extern void SpuGetReverbModeType(long *mode);
extern void SpuGetReverbModeDepth(short *depth_left, short *depth_right);
extern void SpuGetReverbModeDelayTime(long *delay);
extern void SpuGetReverbModeFeedback(long *feedback);
typedef struct 
{
  char status;
  char pad1;
  char pad2;
  char pad3;
  long last_size;
  unsigned long buf_addr;
  unsigned long data_addr;
} SpuStVoiceAttr;
typedef struct 
{
  long size;
  long low_priority;
  SpuStVoiceAttr voice[24];
} SpuStEnv;
typedef void (*SpuStCallbackProc)(unsigned long, long);
extern SpuStEnv *SpuStInit(long);
extern long SpuStQuit(void);
extern long SpuStGetStatus(void);
extern unsigned long SpuStGetVoiceStatus(void);
extern long SpuStTransfer(long flag, unsigned long voice_bit);
extern SpuStCallbackProc SpuStSetPreparationFinishedCallback(SpuStCallbackProc func);
extern SpuStCallbackProc SpuStSetTransferFinishedCallback(SpuStCallbackProc func);
extern SpuStCallbackProc SpuStSetStreamFinishedCallback(SpuStCallbackProc func);
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef long long s64;
typedef float f32;
typedef double f64;
typedef volatile unsigned char vu8;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;
typedef struct Unk8002D5B4
{
  u8 unk_00[4];
  u8 unk_04[4];
  u8 unk_08;
  u8 unk_09;
} Unk8002D5B4;
typedef struct Unk8006CE80
{
  u16 unk_00;
  u16 unk_02;
  u32 *unk_04;
  u32 unk_08;
} Unk8006CE80;
typedef struct Unk8006CE34
{
  u32 unk_00;
  u32 unk_04;
  u32 unk_08;
  u32 unk_0C;
} Unk8006CE34;
typedef struct Unk8006E61C
{
  u16 unk_00;
  u8 *unk_04;
  u8 *unk_08;
} Unk8006E61C;
typedef struct Unk3F8F8
{
  u32 unk_00;
  RECT rect;
  u8 pad_0C[0x4];
} Unk3F8F8;
typedef struct Unk5F134SP
{
  u32 unk_00;
  s32 unk_04;
  s16 unk_08;
  s16 unk_0A;
  u8 pad_0C[0x34];
} Unk5F134SP;
typedef struct Unk463ECSP
{
  u8 pad_00[0x20];
  u32 unk_20;
  u8 pad_24[0xC];
  s32 unk_30;
  s32 unk_34;
  s32 unk_38;
  u8 pad_3C[0x4];
  s32 unk_40;
  s32 unk_44;
  s32 unk_48;
  u8 pad_4C[0x24];
  SVECTOR unk_70[4];
  s32 unk_90;
  s32 unk_94;
  u8 pad_98[0x28];
  s32 unk_C0;
  u8 pad_C4[0x50];
  volatile s32 unk_114;
} Unk463ECSP;
typedef struct Unk463ECF
{
  u16 unk_00;
  u16 unk_02;
  u16 unk_04;
  u16 unk_06;
  u32 unk_08;
  u32 unk_0C;
  u16 unk_10;
  u16 unk_12;
  u16 unk_14;
  u8 unk_16;
  s8 unk_17;
} Unk463ECF;
typedef union Unk3DBD0W
{
  s32 w;
  u16 h;
} Unk3DBD0W;
typedef struct Unk3CCB0SP
{
  u8 pad_00[0x8];
  u32 unk_08;
  u32 unk_0C;
  u32 unk_10;
  u32 unk_14;
  u8 pad_18[0x10];
  s16 unk_28;
  s16 unk_2A;
  s16 unk_2C;
  u8 pad_2E[0x12];
  s32 unk_40;
  s32 unk_44;
  s32 unk_48;
  u8 pad_4C[0x4];
  u8 unk_50[0x20];
  s16 unk_70;
  s16 unk_72;
  s16 unk_74;
  u8 pad_76[0x2];
  s16 unk_78;
  s16 unk_7A;
  s16 unk_7C;
  u8 pad_7E[0x2];
  s16 unk_80;
  s16 unk_82;
  s16 unk_84;
  u8 pad_86[0x2];
  s16 unk_88;
  s16 unk_8A;
  s16 unk_8C;
  u8 pad_8E[0x6];
  s32 unk_94;
} Unk3CCB0SP;
typedef struct Unk44D24SP
{
  s16 unk_00;
  u16 unk_02;
  u8 pad_04[0x4];
  Unk3DBD0W unk_08;
  Unk3DBD0W unk_0C;
  Unk3DBD0W unk_10;
  Unk3DBD0W unk_14;
  u8 pad_18[0x8];
  s32 unk_20;
  u16 unk_24;
  u8 pad_26[0xA];
  s32 unk_30;
  s32 unk_34;
  s32 unk_38;
  u8 pad_3C[0x4];
  s32 unk_40;
  s32 unk_44;
  s32 unk_48;
  u8 pad_4C[0x4];
  u16 unk_50;
  u8 pad_52[0x6];
  u16 unk_58;
  u8 pad_5A[0x16];
  s16 unk_70;
  s16 unk_72;
  s16 unk_74;
  u8 pad_76[0x2];
  s16 unk_78;
  s16 unk_7A;
  s16 unk_7C;
  u8 pad_7E[0x2];
  s16 unk_80;
  s16 unk_82;
  s16 unk_84;
  u8 pad_86[0x2];
  s16 unk_88;
  s16 unk_8A;
  s16 unk_8C;
} Unk44D24SP;
typedef struct Unk45CC4SP
{
  s16 unk_00;
  s16 unk_02;
  u8 pad_04[0x4];
  Unk3DBD0W unk_08;
  Unk3DBD0W unk_0C;
  Unk3DBD0W unk_10;
  Unk3DBD0W unk_14;
  u8 pad_18[0x8];
  u8 *unk_20;
  u16 unk_24;
  u8 pad_26[0xA];
  Unk3DBD0W unk_30;
  Unk3DBD0W unk_34;
  s32 unk_38;
  u8 pad_3C[0x14];
  u16 unk_50;
  u8 pad_52[0x6];
  u16 unk_58;
  u8 pad_5A[0x16];
  s16 unk_70;
  s16 unk_72;
  s16 unk_74;
  u8 pad_76[0x2];
  s16 unk_78;
  s16 unk_7A;
  s16 unk_7C;
  u8 pad_7E[0x2];
  s16 unk_80;
  s16 unk_82;
  s16 unk_84;
  u8 pad_86[0x2];
  s16 unk_88;
  s16 unk_8A;
  s16 unk_8C;
  u8 pad_8E[0x2];
  s32 unk_90;
  s32 unk_94;
  u8 pad_98[0x28];
  s32 unk_C0;
  u8 pad_C4[0xC];
  u8 unk_D0[0x14];
  s32 unk_E4;
  s32 unk_E8;
  s32 unk_EC;
  u8 pad_F0[0x10];
  s16 unk_100;
  s16 unk_102;
  s16 unk_104;
  u8 pad_106[0x2];
  u16 unk_108;
  u16 unk_10A;
  u8 pad_10C[0x10];
  u8 unk_11C[0x14];
} Unk45CC4SP;
typedef struct Unk45CC4E
{
  u8 unk_00;
  u8 unk_01;
  u8 unk_02;
  u8 unk_03;
  u16 unk_04;
  u16 unk_06;
  u8 unk_08;
  u8 unk_09;
  u8 unk_0A;
  u8 unk_0B;
} Unk45CC4E;
typedef union Unk45CC4UV
{
  u16 h;
  u8 b[2];
} Unk45CC4UV;
typedef struct Unk45CC4T
{
  u32 addr : 24;
  u32 len : 8;
} Unk45CC4T;
typedef struct Unk45CC4P
{
  u32 unk_00;
  u32 unk_04;
  u16 unk_08;
  u16 unk_0A;
  Unk45CC4UV unk_0C;
  u16 unk_0E;
  u16 unk_10;
  u16 unk_12;
  Unk45CC4UV unk_14;
  u16 unk_16;
  u16 unk_18;
  u16 unk_1A;
  Unk45CC4UV unk_1C;
  u16 unk_1E;
  u16 unk_20;
  u16 unk_22;
  Unk45CC4UV unk_24;
  u16 unk_26;
} Unk45CC4P;
typedef struct Unk453E0SP
{
  s16 unk_00;
  s16 unk_02;
  s16 unk_04;
  u8 pad_06[0x2];
  Unk3DBD0W unk_08;
  Unk3DBD0W unk_0C;
  Unk3DBD0W unk_10;
  Unk3DBD0W unk_14;
  u8 pad_18[0x8];
  u8 *unk_20;
  u16 unk_24;
  u8 pad_26[0xA];
  Unk3DBD0W unk_30;
  Unk3DBD0W unk_34;
  Unk3DBD0W unk_38;
  u8 pad_3C[0x14];
  u16 unk_50;
  u8 pad_52[0x6];
  u16 unk_58;
  u8 pad_5A[0x16];
  s16 unk_70;
  s16 unk_72;
  s16 unk_74;
  u8 pad_76[0x2];
  s16 unk_78;
  s16 unk_7A;
  s16 unk_7C;
  u8 pad_7E[0x2];
  s16 unk_80;
  s16 unk_82;
  s16 unk_84;
  u8 pad_86[0x2];
  s16 unk_88;
  s16 unk_8A;
  s16 unk_8C;
  u8 pad_8E[0x2];
  s32 unk_90;
  s32 unk_94;
  u8 pad_98[0x20];
  u16 unk_B8;
  u16 unk_BA;
  u8 pad_BC[0x4];
  s32 unk_C0;
  u8 pad_C4[0x8];
  s32 unk_CC;
  u8 pad_D0[0x14];
  s32 unk_E4;
  s32 unk_E8;
  s32 unk_EC;
  u16 unk_F0;
  u16 unk_F2;
  u16 unk_F4;
  u16 unk_F6;
  u16 unk_F8;
  u16 unk_FA;
  u16 unk_FC;
  u16 unk_FE;
  s16 unk_100;
  s16 unk_102;
  s16 unk_104;
  u8 pad_106[0x2];
  u16 unk_108;
  u16 unk_10A;
  u8 pad_10C[0x30];
  u16 unk_13C;
} Unk453E0SP;
typedef union Unk453E0UV
{
  u16 h;
  u8 b[2];
} Unk453E0UV;
typedef struct Unk453E0T
{
  u32 addr : 24;
  u32 len : 8;
} Unk453E0T;
typedef struct Unk453E0P
{
  u32 unk_00;
  u32 unk_04;
  u16 unk_08;
  u16 unk_0A;
  u16 unk_0C;
  u16 unk_0E;
  u16 unk_10;
  u16 unk_12;
  Unk453E0UV unk_14;
  u16 unk_16;
  u16 unk_18;
  u16 unk_1A;
  Unk453E0UV unk_1C;
  u16 unk_1E;
  u16 unk_20;
  u16 unk_22;
  Unk453E0UV unk_24;
  u16 unk_26;
} Unk453E0P;
typedef struct Unk44D24E
{
  u8 unk_00;
  u8 unk_01;
  u8 unk_02;
  u8 unk_03;
  u16 unk_04;
  u16 unk_06;
  u8 unk_08;
  u8 unk_09;
  u8 unk_0A;
  u8 unk_0B;
} Unk44D24E;
typedef struct Unk3DBD0SP
{
  s16 unk_00;
  s16 unk_02;
  u8 pad_04[0x20];
  u16 unk_24;
  u8 pad_26[0xA];
  Unk3DBD0W unk_30;
  Unk3DBD0W unk_34;
  s32 unk_38;
  u8 pad_3C[0x34];
  s16 unk_70;
  s16 unk_72;
  s16 unk_74;
  u8 pad_76[0x1E];
  s32 unk_94;
  u8 pad_98[0x38];
  u8 unk_D0[0x14];
  s32 unk_E4;
  s32 unk_E8;
  s32 unk_EC;
  u8 pad_F0[0x10];
  s16 unk_100;
  s16 unk_102;
  s16 unk_104;
  u8 pad_106[0x2];
  u16 unk_108;
  u16 unk_10A;
} Unk3DBD0SP;
typedef struct Unk41284
{
  u32 unk_00;
} Unk41284;
typedef struct Unk41344
{
  u16 unk_00;
  u16 unk_02;
  u32 unk_04;
  u32 unk_08;
  u32 unk_0C;
} Unk41344;
typedef struct Unk42710A
{
  u8 unk_00;
  u8 unk_01;
  u8 unk_02;
} Unk42710A;
typedef struct Unk42710B
{
  s8 unk_00;
  s8 unk_01;
} Unk42710B;
typedef struct Unk42710
{
  u8 unk_00;
  u8 unk_01;
  u8 unk_02;
  u8 unk_03;
  u8 unk_04;
  u8 unk_05;
  u16 unk_06;
  Unk42710A unk_08[3];
  u8 unk_11;
  u8 unk_12;
  u8 unk_13;
  u32 unk_14;
  u32 unk_18;
  u32 unk_1C;
  u16 unk_20;
  u16 unk_22;
  u8 unk_24;
  u8 unk_25;
  u8 unk_26;
  u8 unk_27;
  u8 unk_28;
  u8 unk_29;
  u16 unk_2A;
  Unk42710B unk_2C[4];
  u8 unk_34[0xD];
  u8 unk_41;
  u8 unk_42;
  u8 unk_43;
  u8 unk_44;
  u8 unk_45;
  u8 pad_46[0x2];
  u32 unk_48;
  u32 unk_4C;
  u8 pad_50[0x4];
  u32 unk_54;
  u8 pad_58[0xE];
  u8 unk_66;
  u8 pad_67[0x1];
  u8 unk_68;
  u8 unk_69;
  u8 pad_6A[0x4];
  u16 unk_6E;
  u8 pad_70[0x17];
  u8 unk_87;
  u8 pad_88[0x4];
} Unk42710;
typedef struct Unk40CBCC
{
  u32 unk_00;
} Unk40CBCC;
typedef struct Unk40CBCA
{
  Unk40CBCC *unk_00;
  u32 unk_04;
} Unk40CBCA;
typedef struct Unk40CBCB
{
  u32 unk_00;
  s32 unk_04;
} Unk40CBCB;
typedef struct Unk8006CE44
{
  u32 unk_00;
  Unk40CBCB *unk_04;
} Unk8006CE44;
typedef struct Unk43A68
{
  u8 pad_00[0x4];
  u16 unk_04;
} Unk43A68;
typedef struct Unk46C20A
{
  s16 unk_00;
  s16 unk_02;
  u8 pad_04[0x4];
} Unk46C20A;
typedef struct Unk46C20B
{
  s32 unk_00;
  s32 unk_04;
  s32 unk_08;
  s32 unk_0C;
  s32 unk_10;
  s32 unk_14;
  s32 unk_18;
  s32 unk_1C;
  s32 unk_20;
  s32 unk_24;
} Unk46C20B;
typedef struct Unk46E38A
{
  u32 unk_00;
  u32 unk_04;
} Unk46E38A;
typedef struct Unk8006E7F0
{
  Unk46E38A *unk_00;
  u16 unk_04;
} Unk8006E7F0;
typedef struct Unk3E39C
{
  u8 unk_00[4];
  u8 unk_04[4];
  u8 unk_08[4];
  u8 unk_0C[4];
} Unk3E39C;
typedef struct Unk80083968
{
  u8 unk_00;
  u8 pad_01[0x3];
  s32 unk_04;
  s32 unk_08;
  u8 pad_0C[0xB];
  u8 unk_17;
} Unk80083968;
typedef struct Unk800777AC
{
  u8 unk_00;
  u8 pad_01[0x1];
  u8 unk_02;
  u8 unk_03;
  u16 unk_04;
  u16 unk_06;
  u8 unk_08;
  u8 unk_09;
  u8 unk_0A;
  u8 unk_0B;
} Unk800777AC;
typedef struct Unk80080AB4
{
  u8 unk_00[4];
  u8 unk_04;
  u8 unk_05;
} Unk80080AB4;
typedef struct Unk80081518
{
  u16 unk_00;
} Unk80081518;
typedef struct Unk8008151A
{
  u16 unk_00;
} Unk8008151A;
typedef struct Unk80081520
{
  u16 unk_00;
} Unk80081520;
typedef struct Unk80081522
{
  u16 unk_00;
} Unk80081522;
typedef struct Unk80082E60
{
  u32 unk_00;
  void (*unk_04)(void);
  union 
  {
    u16 h;
    u8 b;
  } unk_08;
  u8 unk_0A;
  u8 unk_0B;
  u8 unk_0C;
  u8 unk_0D;
  u8 unk_0E;
  u8 unk_0F;
  u16 unk_10;
  u16 unk_12;
  u16 unk_14;
  u16 unk_16;
  u8 unk_18;
} Unk80082E60;
typedef struct Unk80083120
{
  s16 unk_00;
  s16 unk_02;
  s16 unk_04;
  s16 unk_06;
} Unk80083120;
typedef struct Unk80083160
{
  u8 *unk_00;
  u16 unk_04;
  u8 pad_06[0x2];
  u32 unk_08;
  u32 unk_0C;
  u32 unk_10;
  u8 pad_14[0x94];
  u32 unk_A8;
  u16 unk_AC;
  u16 unk_AE;
  u16 unk_B0;
  u16 unk_B2;
  u32 unk_B4;
  u16 unk_B8;
  u16 unk_BA;
  u16 unk_BC;
  u16 unk_BE;
  u16 unk_C0;
  u16 unk_C2;
  s16 unk_C4;
  s16 unk_C6;
  s16 unk_C8;
  u16 unk_CA;
  u32 unk_CC;
  u8 pad_D0[0x40];
  u32 unk_110;
  u8 pad_114[0x40];
  u32 unk_154;
  u8 pad_158[0x40];
  u32 unk_198;
  u8 pad_19C[0x40];
  u32 unk_1DC;
  u32 unk_1E0;
  u32 unk_1E4;
  u32 unk_1E8;
  u32 unk_1EC;
  u16 unk_1F0;
} Unk80083160;
typedef struct Unk80083462
{
  u16 unk_00;
  u8 pad_02[0x4];
  u16 unk_06;
  u16 unk_08;
} Unk80083462;
typedef struct Unk80083958
{
  u32 unk_00;
  u8 unk_04;
  u8 unk_05;
  u16 unk_06;
  u16 unk_08;
  u16 unk_0A;
} Unk80083958;
typedef struct Unk80083CA8
{
  u32 unk_00;
  u16 unk_04;
  u16 unk_06;
  u16 unk_08;
} Unk80083CA8;
typedef struct Unk44724Blk
{
  u8 unk_00[4];
  u8 unk_04[4];
} Unk44724Blk;
typedef struct Unk80083178
{
  u8 pad_00[0x94];
  SVECTOR unk_94[4];
  u32 unk_B4;
  u32 unk_B8;
  u8 pad_BC[0x1C];
  u32 unk_D8;
} Unk80083178;
typedef struct Unk6CD30
{
  u8 pad_00[0x1C];
  s32 unk_1C;
} Unk6CD30;
extern Unk6CD30 D_8006CD30;
typedef struct Unk80082660
{
  u8 unk_00;
  s8 unk_01;
  s16 unk_02;
  u32 unk_04;
} Unk80082660;
typedef struct Unk80084960
{
  u32 unk_00;
  s32 unk_04;
  u32 unk_08;
  s32 unk_0C;
  u8 pad_10[0x4];
  s32 unk_14;
  u32 unk_18;
  s32 unk_1C;
  u8 pad_20[0x8];
  u32 unk_28;
  u32 unk_2C;
  u8 unk_30;
  u8 pad_31[0x7];
  s16 unk_38;
  u16 unk_3A;
  u8 pad_3C[0x4];
  s16 unk_40;
  u8 pad_42[0x2];
  u32 unk_44;
  u32 unk_48;
  u8 unk_4C;
  u8 unk_4D;
  u8 unk_4E;
  u8 pad_4F[0x1];
  s16 unk_50;
  u16 unk_52;
  s16 unk_54;
  u16 unk_56;
  u32 unk_58;
  u8 unk_5C;
  u8 unk_5D;
  u8 pad_5E[0x6];
  u32 unk_64;
  u32 unk_68;
  u8 unk_6C;
  u8 unk_6D;
  u8 unk_6E;
  u8 pad_6F[0x1];
  u32 unk_70;
  u8 pad_74[0x4];
  u8 unk_78;
  u8 pad_79[0x7];
  u32 unk_80;
  u32 unk_84;
  u8 unk_88;
  u8 unk_89;
  u8 unk_8A;
  u8 pad_8B[0x1];
  u32 unk_8C;
  u8 pad_90[0x8];
  u8 unk_98;
  u8 pad_99[0x3];
} Unk80084960;
void func_80035AF8(u8 *);
void func_80038A08(void);
void func_80038A00(void);
void func_80038478(u8 *);
void func_80038588(u8 *);
void func_800385E8(u8 *);
void func_80038648(u8 *);
void func_8004D09C(u8 *);
void func_8004D0E4(u8 *);
void func_80039AE8(void);
void func_80038464(u8 *);
extern u32 D_8006ADB8[];
extern u32 D_80083168[];
extern u8 D_80071298[];
extern u32 D_80071250[];
extern u8 D_80083D08[];
typedef struct Unk80083D08
{
  u32 unk_00;
  u16 unk_04;
  s16 unk_06;
} Unk80083D08;
extern Unk80083D08 D_80083D08s[] asm("D_80083D08");
extern u8 D_8006ADBC[];
extern u8 D_8007382B[];
extern s32 D_80073830[];
extern u8 D_800820A8[];
extern u8 D_80081EB0[];
extern u8 D_800713E4[];
extern Unk80084960 D_80084960[];
extern u32 D_80073734[];
extern u8 D_8006AE1C[];
extern u8 D_8006AE34[];
extern u8 D_8006AE4C[];
extern u8 D_8006AE64[];
extern u8 D_8006AE7C[];
extern u8 D_8006AEAC[];
extern u8 D_80016000[];
extern u8 D_80023000[];
extern u8 D_8008152C[];
extern u32 D_8008152Cs asm("D_8008152C");
typedef struct Unk80086C00
{
  s16 unk_00;
  s16 unk_02;
  u32 unk_04;
  u16 unk_08;
  u16 unk_0A;
} Unk80086C00;
extern Unk80086C00 D_80086C00[];
typedef struct Unk80085FA8
{
  u32 unk_00;
  u32 unk_04;
  u32 unk_08;
  u8 pad_0C[0x4];
  u32 unk_10;
  u32 unk_14;
  u8 pad_18[0x8];
  u32 unk_20;
  u32 unk_24;
  u8 pad_28[4];
  u32 unk_2C;
  u32 unk_30;
  u8 pad_34[0x8];
  u32 unk_3C;
  u32 unk_40;
  u32 unk_44;
  u8 pad_48[0x2];
  u8 unk_4A;
  u8 unk_4B;
  u8 unk_4C;
  u8 pad_4D[3];
} Unk80085FA8;
extern Unk80085FA8 D_80085FA8s[] asm("D_80085FA8");
typedef struct Unk80086A40
{
  s16 unk_00;
  u8 pad_02[0x2];
  u8 *unk_04;
  u32 unk_08;
  u8 pad_0C[0x4];
  u32 unk_10;
  u32 unk_14;
  u8 unk_18;
  u8 unk_19;
  u8 unk_1A;
  u8 unk_1B;
} Unk80086A40;
extern Unk80086A40 D_80086A40[];
extern u32 D_8006AFDC[];
extern u32 D_8006AFE8[];
extern u32 D_8006AFF4[];
extern u32 D_8006B000[];
extern u8 *D_80080A90;
extern u32 D_80082D58[];
extern u8 D_800212DC[];
extern u8 D_80086CC0[];
extern u32 D_800869B4;
extern u8 D_80085FA8[];
extern u32 D_8006B1A8[];
extern u32 D_800814A8;
extern u8 D_80083780[];
extern u32 D_800847D4;
extern s16 D_80086D50;
extern u32 D_80085FA4[];
extern u32 D_800869B0[];
extern u8 D_80080F40[8];
extern u8 D_80081010[8];
extern u8 D_80080F60[8];
extern u8 D_8006ADEC[];
extern u8 D_80080B54[8];
extern u8 D_80080B88[8];
extern u8 D_80080B90[8];
extern u8 D_8006A908[];
extern u32 D_8006A8B4[];
extern u32 D_8006CD50[];
extern s8 D_8006B1EC[];
extern u32 D_800DCF54[];
extern u8 D_80080B70[];
extern u8 D_80082414[];
extern u8 D_80081FDC[];
extern s16 D_8006ADE8[];
extern u32 D_8008099C;
typedef struct Unk80073414
{
  u8 unk_00;
  u8 pad_01;
  u8 unk_02;
  u8 pad_03[0x9];
  u8 *unk_0C;
  u8 unk_10;
  u8 pad_11[0x3];
} Unk80073414;
extern Unk80073414 D_80073414[];
extern u32 D_8006A944;
extern u32 D_8006A948;
extern u32 D_8006AC5C[];
extern const u32 D_80080A50;
extern u32 D_80013628;
extern u32 D_80081550;
extern u32 D_80081554;
extern u32 D_80081558;
typedef struct Unk80081568
{
  u32 unk_00;
  u32 unk_04;
} Unk80081568;
extern u8 D_80085458[];
extern s16 D_800847F0[];
extern u8 D_80082D08[];
extern u8 D_80082040[];
extern u8 D_80082538[];
extern u8 D_80084478[];
extern u8 D_80084878[];
extern u32 D_80081568;
extern u32 D_80080B58;
extern u32 D_80080B5C;
extern u32 D_80080B60;
extern u32 D_80080B64;
extern u32 D_80080B94;
extern s32 D_80080B98;
extern u8 *D_80081540;
extern u8 D_80080B1B;
extern u8 D_80080B1C;
extern u8 D_80080B18[];
extern u32 D_800737C0[];
extern u32 D_80085F9C[];
extern u8 D_800330FC[];
extern u8 D_80033104[];
extern u8 D_800737D0[];
extern u32 D_80085F98[];
extern u32 D_80071660;
extern u32 D_80071664[];
extern u32 D_80071668[];
extern u32 D_8007166C;
extern u32 D_80071670[];
extern u32 D_80071674[];
extern u32 D_80071678;
extern u32 D_8007167C[];
extern u32 D_80071680[];
extern u8 D_8007164C[];
extern u32 D_80080B80;
extern u32 D_80080B84;
extern u32 D_80071654[];
extern u8 D_80071644[];
extern u32 D_80083D98[];
extern u8 D_80080B68[8];
extern u32 D_800714A4[];
extern u8 D_80080B6C[8];
extern s8 D_800DCF4D;
extern u32 D_80081460;
extern s32 D_80080A6C;
extern u32 D_80081528;
extern u8 D_8006B200[];
typedef struct Unk8006B200
{
  u32 unk_00;
  u32 unk_04;
} Unk8006B200;
typedef struct Blk40
{
  u32 w[0x10];
} Blk40;
typedef struct Blk20
{
  u32 w[8];
} Blk20;
typedef struct Blk28
{
  u32 w[0xA];
} Blk28;
typedef struct Blk30
{
  u32 w[0xC];
} Blk30;
extern Unk8006B200 D_8006B200s[] asm("D_8006B200");
extern u8 D_80119000[];
extern u8 D_80126000[];
extern u32 D_8002E5D8[];
extern u32 D_8002E5E8[];
extern u32 D_800710E4[];
extern s16 D_8006A94C[];
extern RECT D_800809A8[];
extern RECT D_800809B0[];
extern u8 D_80080B50[];
extern u8 D_800714B0[];
extern u8 D_801B9000[];
extern u32 D_80084538[];
extern u32 D_800847C0[];
extern u32 D_80084768[];
extern s16 D_800848F8[];
extern u8 D_80084918[];
extern u32 D_800847DC;
extern u32 D_80084758[];
extern u32 D_8008475C[];
extern u32 D_80084760[];
extern u32 D_80084764[];
extern u8 D_80084858[];
extern u8 D_800821CC[];
extern u8 D_80081F14[];
extern s32 D_800D0728[];
extern u16 D_8007142C[];
extern u8 D_8007147C[];
extern u32 D_80073740[];
extern u8 D_80080B20[];
extern u8 D_800712FC[];
extern u32 D_80084904;
extern u32 D_80084904a[] asm("D_80084904");
extern u32 D_80071FF0[];
extern u32 D_800847D0[];
extern u8 D_80080B34[];
extern u8 D_80080B40[];
extern u8 D_800816C0[];
extern u8 D_8007216C[];
extern u32 D_80080A80;
extern u32 D_8006B008[];
extern u32 D_800D0858[];
extern Unk80082660 D_80082660[];
extern u32 D_800C3174[];
extern u32 D_800C321C[];
extern u32 D_800C3960[];
extern const u8 D_8002D000[];
extern const u8 D_8002D010[];
extern const u8 D_8002D020[];
extern const s8 D_8002D03C[];
extern u32 D_8006ADC0[];
extern u8 D_800812C8[];
extern u8 D_800812D0[];
extern u32 D_800737A4[];
extern u32 D_80073824[];
extern u8 D_800712AC[];
extern u8 D_800712B0[];
extern u32 D_8007361C[];
extern u8 D_80080B48[];
extern Unk41284 D_80080B9C;
extern Unk41284 D_80080C1C;
extern u8 D_80071684[];
extern u8 D_800717B4[];
extern u32 D_8007179C[];
extern u8 D_800717BC[];
extern s16 D_8008480A[];
extern u8 D_800FC000[];
extern u8 D_800713FC[];
extern u8 D_80083D38[];
typedef struct Unk7359C
{
  u32 unk_00;
  u32 unk_04;
  u8 pad_08[0xC];
} Unk7359C;
extern Unk7359C *D_8007359C[];
extern u8 *D_800713F8[];
extern u8 D_800717D0[];
extern u8 D_800717E8[];
extern s16 D_8008480C[];
extern s16 D_80083D78[];
extern u32 D_800712B4[];
extern s16 D_80082A38[];
extern u32 D_80082A38w[] asm("D_80082A38");
extern u32 D_80082AB8[];
extern u32 D_80083170[];
extern s16 D_800847F6[];
extern u32 D_80085FCC[];
extern u16 D_80073828[];
extern u8 D_8007382A[];
extern u8 D_80082B4B[];
extern u32 D_800737A8[];
extern u32 D_800869C0[];
extern u32 D_80084130[];
extern u16 D_80084778[];
extern s16 D_80084808[];
extern u32 D_80086D4C[];
extern u32 D_80073470;
extern u32 D_80080A7C;
extern u8 D_80080A84;
extern u8 D_80080A85;
extern u8 D_80080A86;
extern u8 D_80080A87;
extern s8 D_80080A88;
extern s8 D_80080A89;
extern u8 D_80080A8A;
extern u32 D_80080A8C;
extern s16 D_80080A94;
extern s16 D_80080A98;
extern u16 D_80080A9C;
extern u8 D_80080AA0;
extern u16 D_80080AA4;
extern u16 D_80080AA6;
extern u16 D_80080AA8;
extern u8 D_80080AAA;
extern u16 D_80080AAC;
extern u32 D_80080AB0;
extern s16 D_80080ABC;
extern s16 D_80080ABE;
extern u8 D_80080AC0;
extern u8 D_80080AC8;
extern u8 D_80080AD0;
extern u16 D_80080AD2;
extern u16 D_80080AD4;
extern u32 D_80080AD8;
extern u32 D_80080ADC;
extern u8 D_80080AF0[];
extern u8 D_80080AF3;
extern s16 D_80080AFC;
extern u16 D_80080B00;
extern u16 D_80080B08;
extern u16 D_80080B0A;
extern u8 D_80080C50;
extern s16 D_8008146C;
extern u32 D_80081478[];
extern u32 D_80081480;
extern u32 D_8008148C;
extern u32 D_80081490;
extern u32 D_80081494;
typedef struct UnkVec
{
  s32 unk_00;
  s32 unk_04;
  s32 unk_08;
  s32 unk_0C;
  s32 unk_10;
  s32 unk_14;
} UnkVec;
typedef struct UnkNode
{
  struct UnkNode *unk_00;
  struct UnkNode **unk_04;
  UnkVec *unk_08;
  u32 unk_0C;
  u32 unk_10;
  struct UnkNode *unk_14;
  struct UnkNode *unk_18;
  u16 unk_1C;
  u16 unk_1E;
  u8 payload[0];
} UnkNode;
extern UnkNode D_80082D38;
typedef struct Unk44144
{
  u32 unk_00;
  u32 unk_04;
  s16 unk_08;
  s16 unk_0A;
  s16 unk_0C;
} Unk44144;
extern UnkNode *D_80081498;
extern u32 D_800814A0;
extern u8 D_800814A4;
extern u8 D_800814AC;
extern u32 D_800814B0[1];
extern CdlLOC D_800814B8;
extern u32 D_800814B4[1];
extern u32 D_800814C8;
extern u32 D_800814CC;
extern u8 D_800814D0[4];
extern u8 D_800814D1;
extern u8 D_800814D2[1];
extern u8 D_800814D3[1];
extern u8 D_800814D4;
extern s32 *D_800814E0;
extern u16 D_800814E8;
extern s32 D_800814F0[2];
extern s32 D_800814F8[2];
extern u16 D_80081500;
extern u32 D_80081508;
extern u32 *D_80080AF4[];
extern u32 *D_8006E704[];
extern u8 D_801BEE40[];
extern u8 D_801C4640[];
typedef struct Unk8006E6F4
{
  u8 *unk_00;
  u8 *unk_04;
} Unk8006E6F4;
extern Unk8006E6F4 D_8006E6F4[];
extern u32 D_80081510;
extern u16 D_8008151C;
extern u16 D_8008151E;
extern u16 D_80081524;
extern u16 D_80081526;
extern u8 D_800830C0[];
extern u32 D_80081468[2];
extern u8 D_801D8D7A[];
extern u8 D_801E964E[];
extern u8 D_800830E8[];
extern u32 D_80082EC0[0x80];
extern u32 D_80083110[4];
extern u32 D_800835E8[];
extern void (*D_80083C68[])(void);
extern u32 D_80083778[];
extern u32 D_80083360[0x20];
extern u32 D_800833E0[0x20];
extern u16 D_80083858[0x40];
extern u16 D_800838D8[0x40];
extern Unk80083968 D_80083968[];
extern const Unk8002D5B4 D_8002D5B4;
extern Unk8006CE34 D_8006CE34;
extern Unk8006CE80 D_8006CE80[];
extern Unk8006E61C D_8006E61C[];
extern Unk8006CE44 D_8006CE44[];
extern s32 D_8006CE6C[];
extern u32 D_8006E7B4[];
extern Unk800777AC D_800777AC;
extern u8 D_80080AB4[];
extern u8 D_80081450[4];
extern u8 D_80081451;
extern u8 D_80081452;
extern Unk80081518 D_80081518;
extern Unk8008151A D_8008151A;
extern Unk80081520 D_80081520;
extern Unk80081522 D_80081522;
extern Unk80082E60 D_80082E60;
extern Unk80083120 D_80083120[8];
extern Unk80083160 D_80083160;
extern u16 D_80083164[];
extern u16 D_80083960[];
extern Unk80083462 D_80083460;
extern Unk80083958 D_80083958;
extern Unk80083CA8 D_80083CA8;
extern Unk80083178 D_80083178;
extern SVECTOR D_80083CE8[4];
extern u8 D_80082E6A;
extern u8 D_80082E6E[];
typedef struct UnkTemplate
{
  u8 unk_00;
  u8 unk_01;
  u8 pad_02[0x2];
  u8 unk_04;
  u8 unk_05;
  u8 pad_06[0x2];
  u32 unk_08;
  u32 unk_0C;
  u32 unk_10;
} UnkTemplate;
typedef struct Unk8006D168
{
  UnkTemplate unk_00;
  u32 unk_14;
} Unk8006D168;
extern Unk8006D168 D_8006D168[];
extern u8 D_8006D160[];
extern u32 D_8006D6D8[];
typedef struct UnkEntry
{
  u32 unk_00;
  u16 unk_04;
  u16 unk_06;
  u32 unk_08;
} UnkEntry;
typedef struct UnkElem
{
  u8 unk_00;
  u8 pad_01[3];
  u32 unk_04;
} UnkElem;
typedef struct UnkSlot
{
  UnkElem *unk_00;
  s8 unk_04;
  u8 unk_05;
  s16 unk_06;
  u32 unk_08;
  u8 unk_0C[0x4];
  u16 unk_10;
  u16 unk_12;
  u16 unk_14;
  u16 unk_16;
  u16 unk_18;
  u16 unk_1A;
  u16 unk_1C;
  u16 unk_1E;
  u16 unk_20;
  u16 unk_22;
  u8 pad_24[0x4];
  u32 unk_28;
} UnkSlot;
void func_80044A50(UnkNode *);
void func_8003DB4C(int *, int);
void func_8003DB6C(int *, int *, int);
void func_800499BC(void);
void func_8004437C(s32, s32);
void func_8004425C(s16);
Unk8006CE34 *func_8003F534(void);
void func_8003F540(u32, u32, u32, u32);
s16 func_80053DA8(u16);
void func_80041284(Unk41284 *);
Unk80083968 *func_8003E4FC(u8, u8 *, s32);
void func_8003E140(s8 *);
void func_8003F80C(u32, s32, s32, s16);
void func_80040A88(void (*)(void));
void func_8003CB08(void);
void func_80044618(s32);
void func_8003F320(void);
void func_8003F5E0(u32);
s16 func_80046AFC(SVECTOR *, SVECTOR *, SVECTOR *, s16);
s32 func_8004491C(UnkNode *, u32);
Unk80083968 *func_8003E39C(u8, s32, void *);
void func_8003E34C(void);
void func_80053F98(void);
void func_80053DCC(s32);
void func_80053DF0(s32);
void func_80053E14(s16);
void func_8006A444(void);
void func_80064688(void);
void func_80046E38(s16, u8 *);
s32 func_80046C20(Unk46C20A *, Unk46C20B *, u16 *);
s32 func_80044724(void);
void func_80043A68(void);
void func_80043B4C(void);
void func_80042710(Unk42710 *, Unk42710 *);
void func_80042640(Unk42710 *, s16);
void func_8003F8F8(Unk3F8F8 *);
void func_80043674(void);
s16 func_8005405C(s16);
s32 func_800A1BD0(u8 *);
void func_800410FC(void);
void func_8003FAD4(void);
void func_8003F7E4(void);
u8 *func_800407C0(u8 *, u8 *);
u8 *func_8004068C(u8 *, u8 *);
void func_80043568(void);
void func_800542BC(void);
void func_80044B48(void);
void func_80046884(RECT *, SVECTOR *, s32);
void func_8003BFE4(void);
void func_8004D70C(void);
void func_800AC3EC(void);
s16 func_800A48F0(s8 *, s8, s8);
void func_800AC4C4(void);
void func_8003F9E0(UnkEntry *);
s32 func_800429E4(u8 *);
void func_80067F20(u32 *, s32, s32, s32, s32);
void func_80042BDC(s8 *, s16);
void func_800482C8(Unk800777AC *, u32 *);
void func_8005FFFC(void);
s32 func_80064584(s32);
s32 func_800644B8(s32);
void func_801768AC(void);
u8 *func_8004CAE8(u8 *, s32);
s32 func_80053428(Unk80083120 *);
s32 func_80053604(Unk80083120 *);
void func_8004EB30(void);
extern u8 D_80126804;
int abs(int);
extern u8 D_80083798[0xA8];
extern u8 D_8006CDB8[0xE];
extern u8 D_800814D8[8];
extern u8 D_8008395C[];
extern u16 D_8008395E[];
void *memcpy(void *, const void *, u32);
char *strcpy(char *, const char *);
int VSync(int);
char *strncpy(char *, char *, int);
void func_80048B28(void);
void func_800894A0(void);
void func_80065034(u8 *, u8 *, u8 *);
void func_80040418(void);
extern u32 *D_8006CDC8[];
extern u8 D_801C9E40[];
extern u16 *D_8006E7F0[];
extern DRAWENV D_801DA714;
extern u32 D_801DA784;
extern DISPENV D_801DA770;
extern u32 D_801DA72C[];
extern u8 D_801EAFE8[];
extern u16 D_80013714;
extern u8 D_800E2968;
extern u8 D_800E6000[];
extern u32 D_80189394;
extern u32 D_801B8EB8;
extern u32 D_8008333C[];
extern u16 D_80083CAE[];
typedef struct Unk800E3E48
{
  u8 pad_00[0x14];
  u32 unk_14;
  u8 pad_18[0x4];
  u32 unk_1C;
  u8 pad_20[0x28];
  u8 unk_48;
  u8 pad_49[0x43];
} Unk800E3E48;
extern Unk800E3E48 D_800E3E48[];
typedef struct Unk8006DE24
{
  u8 pad_00[0x10];
  u8 unk_10;
  u8 pad_11[0x3];
} Unk8006DE24;
extern Unk8006DE24 D_8006DE24[];
extern s32 D_80012090;
s32 rand(void);
void func_8004AB7C(void);
void bzero(void *, s32);
extern u8 D_80080AA0;
extern u8 D_800E3D20;
extern u8 D_800E03EC[];
void func_lo16_80018A70(void);
void func_80099188(s32);
void func_lo16_800161D8(void);
extern Unk80083178 D_80083178;
extern u16 D_80013714;
s32 func_80064584(s32);
s32 func_800644B8(s32);
void func_lo16_800172A0(u8 *p, s32 n);
void func_800C7B38(u8 *);
extern u8 D_80077E00[];
extern u8 D_80077DE8[];
extern u32 D_8001F5B4[];
extern u16 D_8001F6F8[];
u32 func_800A07D0_u(s16, s16, s16, s16) asm("func_800A07D0");
extern u8 D_800DCF5A;
extern s32 D_8008346C;
extern s8 D_80012D52;
extern s8 D_800E3DA0[];
extern u8 D_800E3DB0[];
extern s16 D_80083350;
extern u8 D_8001F660[];
extern u8 D_8001F6A0;
extern u8 D_8001F6A4[];
extern u8 D_8001F6E8[];
extern s16 D_8001F668;
extern u8 D_8001F6A8[];
typedef struct UnkDungeonSlot
{
  u8 unk_00;
  u8 unk_01;
  u8 unk_02;
  u8 unk_03;
} UnkDungeonSlot;
extern UnkDungeonSlot D_800E3548_s[] asm("D_800E3548");
extern s32 D_800E3548_w[] asm("D_800E3548");
extern s32 D_800E3648_w[] asm("D_800E3648");
typedef struct UnkDungeonSpotA
{
  u8 unk_00;
  u8 unk_01;
  u16 unk_02;
  u16 unk_04;
  u8 pad_06[0x1];
  u8 unk_07;
  u32 unk_08;
} UnkDungeonSpotA;
extern UnkDungeonSpotA D_800E36C8[];
typedef struct UnkDungeonCell
{
  u16 unk_00;
  u16 unk_02;
  u16 unk_04;
} UnkDungeonCell;
extern UnkDungeonCell D_800EA000_s[] asm("D_800EA000");
typedef struct UnkDngLo16Grid
{
  UnkDungeonCell *unk_00;
  u8 pad_04[0x10];
  s16 unk_14;
  s16 unk_16;
  s16 unk_18;
  s16 unk_1A;
  s16 unk_1C;
  s16 unk_1E;
} UnkDngLo16Grid;
typedef struct UnkDngLo16Rec8
{
  s32 unk_00;
  s16 unk_04;
  s16 unk_06;
} UnkDngLo16Rec8;
extern UnkDngLo16Rec8 D_80083CE8_s[4] asm("D_80083CE8");
typedef struct UnkDngRoom2970
{
  u16 unk_00;
  u16 unk_02;
  u16 unk_04;
  u16 unk_06;
  s16 unk_08;
  s16 unk_0A;
  u16 unk_0C;
  s16 unk_0E;
  void *unk_10;
} UnkDngRoom2970;
extern UnkDngRoom2970 D_800E2970_s[] asm("D_800E2970");
typedef struct UnkDngMark2C40
{
  u8 unk_00;
  u8 unk_01;
  s16 unk_02;
} UnkDngMark2C40;
extern UnkDngMark2C40 D_800E2C40_s[][0x10] asm("D_800E2C40");
typedef struct UnkDungeonMark
{
  s16 unk_00;
  s16 unk_02;
  s16 unk_04;
  s16 unk_06;
} UnkDungeonMark;
extern UnkDungeonMark D_800E3CD8[];
s32 func_80033BC0();
s16 func_800A6928(u8, u8);
void func_8009A21C(s32, s32, s32);
void func_lo16_80016BF0(s16 x, s16 y, s16 w, s16 h);
void func_lo16_80017480(s16 x, s16 y, s16 w, s16 h, u16 mask);
s16 func_lo16_80017BEC(s16);
void func_lo16_8001D4AC(s16 *p, s16 x);
void func_lo16_8001D5D8(s16 *, s16);
extern s16 D_8008146E;
extern s16 D_8006CCD8[];
extern s16 D_8006CCE8[];
extern u8 D_80044BB0[];
UnkNode *func_8003FC64(s32);
s32 func_8004491C(UnkNode *, u32);
void func_800A5AF0(void);
s16 func_80053DA8(u16);
void func_800542BC(void);
void func_8003F320(void);
void func_8003F5E0(u32);
s16 func_8005405C(s16);
s32 func_800A6DA4(u32, u32);
extern u8 *D_80083478;
s16 func_8009A540(s32, s32, s32, s16);
s16 func_8009A350(s16, s16, s32, u16 *);
s32 func_800BCB04(s32, s32, s16);
void func_8003F6D4(s32, s32, s32 *, s32);
extern u8 D_8014A000[];
extern u8 D_800DDC9C[];
extern u8 D_lo16_8001F584;
s32 func_lo16_8001E660(u8 *a, u8 *b, s32 c, s32 d);
u16 func_800A6D30();
extern s32 D_8001F670;
void func_lo16_8001CFB8(s16 *p, s16 b);
void func_lo16_8001D0F4(s16 *p, s16 b);
extern u16 D_80083460h[] asm("D_80083460");
extern s16 D_80081468h[] asm("D_80081468");
extern s32 D_800E3D70_w[] asm("D_800E3D70");
extern u16 D_800DCE68;
extern u8 D_800E3E40;
extern u32 D_800E296C;
extern s16 D_800E3CCC;
extern s16 D_800E3CCE;
extern u8 D_800DCF4F;
extern u8 *D_80080A90;
extern u8 D_800DCF58;
extern u8 D_800DCF5B;
extern u8 D_80082E6B;
extern u32 D_80012D60;
extern s8 D_800DCF4E;
extern u32 D_80080A80;
extern Unk41284 D_80080AE0;
extern Unk41284 D_80080AE8;
extern Unk41284 D_80080E18;
extern Unk41284 D_80080E20;
extern Unk41284 D_80080EE8;
extern Unk41284 D_80080E30;
u32 func_80048D00(void);
extern u8 D_8001F6F0;
extern u8 *D_800E3D7C;
s16 func_800A697C(u8, u8);
s32 func_lo16_8001EAA4(u8 *, u8 *);
extern s32 D_8001022C;
extern s32 D_80082EB8;
extern s16 D_8008347E;
extern s32 D_800E3D1C;
extern u8 D_800E3CD0;
void func_8004A918(void);
void func_800A9024(s32);
void func_80040AA0(s32);
void func_8009FAC4(void);
void func_lo16_80016EC0(void);
void func_lo16_80017018(void);
void func_lo16_80017068(void);
s16 func_800A4E2C(u8 *, u8 *);
void func_lo16_8001E108(s32 x, s32 y, UnkDungeonCell *c, s32 base, s32 k);
typedef struct UnkDungeonSpotB
{
  u8 pad_00[0x6];
  u8 unk_06;
  u8 unk_07;
  s32 unk_08;
  void *unk_0C;
  s16 unk_10;
  s16 unk_12;
  u16 unk_14;
  u8 pad_16[0x2];
} UnkDungeonSpotB;
extern UnkDungeonSpotB D_800E39C8[];
extern UnkDungeonSlot D_800E3648_s[] asm("D_800E3648");
void func_80044698(void);
s32 func_8004450C(s16);
s32 func_lo16_80019894(s16 i);
void func_80041E28(s32 *, s32 *);
extern s32 D_800E3D6C;
s32 func_800422A8(s32, s32, s32, s32);
extern s32 D_800E3DF0w[] asm("D_800E3DF0");
s16 func_800A71F4(void);
s16 func_800BCA68(u16, u16);
u32 func_800A7A38(u8 *);
void func_lo16_8001E824(u8 *);
void func_lo16_8001EC54(void);
extern u8 D_801C9E40[];
extern u8 D_801DA714_b[] asm("D_801DA714");
extern u8 D_800DDC7C[];
void func_80064624(s32, s32);
typedef struct UnkDngLo16Save4
{
  u8 unk_00[0x4];
} UnkDngLo16Save4;
extern u8 D_80083498[];
extern u8 D_80045340[];
extern u8 D_80082E80[];
void func_lo16_8001A710(void);
void func_lo16_8001CE44(s16 *p, s16 x);
s16 func_lo16_8001AC4C(s16, s16, s16, s32, s8 *);
void func_lo16_8001DC34(s16 *p);
void func_lo16_8001DE2C(void);
extern s32 D_8001F664;
extern s8 D_8001F66C[];
s32 func_lo16_8001ABC8(s16 x, s16 y);
s32 func_lo16_8001A768(s16 *p, s32 x, s32 y, s8 *map, s32 arg4, s32 n, s16 k);
extern s16 D_80083228;
extern u8 D_80012D6C[];
extern s16 D_800DCE60[];
extern s32 D_800E4938[];
extern s32 D_800E3540;
extern s32 D_80081484;
extern s32 D_80081470;
extern s8 D_80082A3B;
extern u8 *D_800E3D18;
extern s32 D_800E3D80[];
extern s32 D_800E3CF8[];
extern s32 D_800E3D48[];
extern u8 D_800DD078[];
extern u8 D_800DD090[];
extern u8 D_800DD0A8[];
extern u8 *D_800DD274[];
extern u8 *D_800DCFB0[];
extern u16 D_800DD264[];
extern u16 D_800DD26C[];
void func_800489F4_4(u8 *, s32, s32, s32) asm("func_800489F4");
UnkNode *func_8003FE78(s32, UnkNode *, s16);
s32 func_80042900(s8 *, s8);
void func_80089AA0(u8 *, UnkVec *, u8 *);
void func_80094988(u8 *, u8 *, s16, s16);
void func_80096088(u8 *, u8 *);
void func_800A2B04(UnkVec *, s32, s32);
s16 func_8009FB34(u16, u16);
void func_8009D380(void);
UnkNode *func_800A6C00(void);
UnkNode *func_800BC26C(void *, s16, s32, s32);
void func_lo16_800165B8(void);
s16 func_lo16_80017F88(s16, s16 *, s16 *, s16);
s16 func_lo16_8001816C_4(s16, s16 *, s16 *, s16) asm("func_lo16_8001816C");
s16 func_lo16_80017EBC(s16 r);
s32 func_lo16_80018304(s16 x, s16 y, s16 z, s16 d);
extern u32 D_8008333C[];
extern UnkDngLo16Grid D_8008333C_g asm("D_8008333C");
s16 func_lo16_80017F88(s16 r, s16 *ox, s16 *oy, s16 f);
extern u8 *D_8001F604[];
extern s16 D_lo16_8001F586;
extern void *D_800DF258[];
u8 *func_8004068C(u8 *, u8 *);
s32 func_lo16_800199C8(s16 r);
void func_lo16_80018464(s16 r);
extern u8 D_80083780[];
extern Unk80083160 D_80083160;
extern u16 D_80082E76;
extern u8 D_8001F62C[];
extern Unk41284 *D_8001F594[];
extern Unk41284 *D_lo16_8001F588[];
extern u8 D_800F0000[];
void func_800A6D98(u32);
void func_800A0E44(void);
void func_800B0544(s16);
void func_80041284(Unk41284 *);
void func_80046E38(s16, u8 *);
void func_800C7D54(s16);
void func_800BC228(s16);
void func_8004D0C8(u32);
s32 func_lo16_80019AF8(void);
void func_lo16_8001E96C(void);
void func_lo16_8001F32C(void);
void func_lo16_80019648(void);
void func_lo16_80019A74(void);
s32 func_lo16_80019684(s16 arg0, s16 arg1, s16 arg2);
void func_lo16_800194C4(s16 n);
void func_80048088(s16);
s32 func_lo16_80018E80(void);
void func_lo16_80017530(void);
void func_lo16_80017560(void);
s16 func_lo16_80017584(s16 x, s16 y, s16 w, s16 h);
void func_lo16_80017668(s16 x, s16 y, s16 w, s16 h, u16 v);
void func_lo16_800176EC(void);
void func_lo16_80019A84(s16 v);
s32 func_lo16_80019AF8(void)
{
  s8 fl[0x10];
  u8 cnt[0x10][4];
  s16 dd;
  s16 x;
  s16 y;
  UnkDngLo16Grid *g;
  UnkDngRoom2970 *room;
  UnkDngRoom2970 *base;
  UnkDngRoom2970 *rc;
  UnkDngRoom2970 *q;
  u8 *qq;
  u8 *cc;
  u8 *cn;
  s16 *pm;
  UnkDngRoom2970 *rn;
  s16 cx;
  s16 cy;
  s16 d;
  UnkDngRoom2970 *qd;
  s32 lim;
  s32 nr;
  s32 i;
  s32 j;
  s32 idx;
  s32 nxt;
  s32 nn;
  s32 mm;
  s16 rx;
  s16 ry;
  s32 rw;
  s16 rh;
  u16 r;
  UnkDngRoom2970 *q2;
  nr = 0;
  lim = 0x400;
  g = (UnkDngLo16Grid *) D_8008333C;
  r = func_800A6D30();
  if ((r & 0x7F) == 0)
  {
    *((s32 *) D_8001F660) = 2;
  }
  else
    if ((r & 0x1F) == 0)
  {
    *((s32 *) D_8001F660) = 3;
  }
  else
  {
    *((s32 *) D_8001F660) = 4;
  }
  r = func_800A6D30();
  if ((r & 0x7F) == 0)
  {
 do { D_8001F664 = 2; } while (0);
  }
  else
    if ((r & 0x1F) == 0)
  {
    D_8001F664 = 3;
  }
  else
  {
    D_8001F664 = 4;
  }
  for (i = 0x20; i > 0; i--)
  {
    qq = &D_8001F6A8[i * 2];
    qq[1] = 0;
    qq[0] = 0;
  }

  D_8001F668 = 0;
  if (((s16) func_800A6DA4(0, 0x200)) < 2)
  {
    nr = 1;
  }
  else
  {
    i = 0;
    y = (D_8001F664 * (*((s32 *) D_8001F660))) - 1;
    while (y >= 0)
    {
      fl[i] = (func_800A6D30() & 3) != 0;
      *((s32 *) cnt[i]) = 0;
      y--;
      i++;
    }

    for (y = 0; y < D_8001F664; y++)
    {
      for (x = 0; x < (*((s32 *) D_8001F660)); x++)
      {
        idx = (y * (*((s32 *) D_8001F660))) + x;
        {
          s8 *pc;
          pc = &fl[idx];
          if ((*pc) > 0)
          {
            rx = func_800A6DA4(0, (u16) (((0x40 / (*((s32 *) D_8001F660))) / 2) - 1)) + (x * (0x40 / (*((s32 *) D_8001F660))));
            ry = func_800A6DA4(0, (u16) (((0x40 / D_8001F664) / 2) - 1)) + (y * (0x40 / D_8001F664));
            rw = func_800A6DA4(0, (u16) (((0x40 / (*((s32 *) D_8001F660))) / 2) - 1));
            rh = func_800A6DA4(0, (u16) (((0x40 / D_8001F664) / 2) - 1)) + 5;
            if (rh < 5)
            {
              rh = 5;
            }
            if (func_lo16_80017584(rx - 2, ry - 2, rw + 9, rh + 4) == 0)
            {
              D_800E2970_s[idx].unk_0A = 1;
              func_lo16_80017668(rx - 2, ry - 2, rw + 9, rh + 4, (u16) (idx + 1));
              room = &D_800E2970_s[idx];
              room->unk_00 = rx + 1;
              room->unk_02 = ry + 1;
              room->unk_04 = rw + 3;
              room->unk_06 = rh - 2;
              nr++;
              nr--;
              nr++;
              nr--;
              room->unk_08 = func_800A6D30() & 0x60;
              nr++;
              *pc = 2;
              *((s32 *) cnt[idx]) += 0x1010101;
            }
            else
            {
              *pc = 0;
              cx = ((x * (0x40 / (*((s32 *) D_8001F660)))) + (func_800A6D30() & 7)) + 6;
              cy = ((y * (0x40 / D_8001F664)) + (func_800A6D30() & 7)) + 6;
              rc = &D_800E2970_s[idx];
              rc->unk_00 = cx;
              rc->unk_02 = cy;
              D_800EA000_s[(cy << g->unk_14) + cx].unk_02 = func_800A6D30() & 0x60;
            }
          }
          else
          {
            cx = ((x * (0x40 / (*((s32 *) D_8001F660)))) + (func_800A6D30() & 7)) + 6;
            cy = ((y * (0x40 / D_8001F664)) + (func_800A6D30() & 7)) + 6;
            rc = &D_800E2970_s[idx];
            rc->unk_00 = cx;
            asm("");
            rc->unk_02 = cy;
            D_800EA000_s[(cy << g->unk_14) + cx].unk_02 = func_800A6D30() & 0x60;
          }
        }
      }

    }

  }
  func_lo16_80017560();
  D_80081468h[3] = nr;
  if (((s16) nr) < 2)
  {
    qd = D_800E2970_s;
    D_80081468h[3] = 1;
    q = qd;
    do
    {
      q->unk_00 = 2;
    }
    while (0);
    q++;
    q--;
    q->unk_02 = 2;
    pm = &g->unk_16;
    nn = (1 << g->unk_14) - 4;
    mm = (1 << (*pm)) - 4;
    q->unk_0A = 1;
    q->unk_04 = nn;
    q->unk_06 = mm;
    q->unk_08 = func_800A6D30() & 0x60;
    func_lo16_8001CE44((s16 *) q, 0);
  }
  else
  {
    for (y = 0; y < D_8001F664; y++)
    {
      for (x = 0; x < (*((s32 *) D_8001F660)); x++)
      {
        idx = (y * (*((s32 *) D_8001F660))) + x;
        if (D_800E2970_s[idx].unk_0A != 0)
        {
          func_lo16_8001CE44((s16 *) (&D_800E2970_s[idx]), idx);
        }
      }

    }

    func_lo16_80019A84(0x4000);
    idx = (func_800A6D30() & 0xFFFF) % (D_8001F664 * (*((s32 *) D_8001F660)));
    d = func_800A6D30() & 6;
    base = D_800E2970_s;
    do
    {
      for (i = 0; i < (D_8001F664 * (*((s32 *) D_8001F660))); i++)
      {
        if ((fl[idx] > 0) && (base[idx].unk_0A != 0))
        {
          break;
        }
        idx = idx + 1;
        idx = idx % (D_8001F664 * (*((s32 *) D_8001F660)));
      }

      if (i >= (D_8001F664 * (*((s32 *) D_8001F660))))
      {
        break;
      }
      y = idx / (*((s32 *) D_8001F660));
      i = 4;
      x = idx % (*((s32 *) D_8001F660));
      nxt = (s16) idx;
      room = &base[idx];
      do
      {
        lim++;
        lim--;
        cc = &cnt[idx][((u16) d) >> 1];
        if ((*cc) != 0)
        {
          dd = d;
          func_lo16_8001A710();
          nxt = (s16) func_lo16_8001A768(&dd, x, y, fl, cnt[0], 1, idx);
          if (nxt >= 0)
          {
            if (func_lo16_8001AC4C((s16) d, dd, idx, nxt, fl) != 0)
            {
              return 1;
            }
            cn = &cnt[nxt][((dd + 4) & 7) >> 1];
            nr = *cc;
            if (y)
            {
              rn = &base[nxt];
            }
            else
            {
              rn = &base[nxt];
            }
            *cc = nr - 1;
            nr = *cn;
            *cn = nr - 1;
            room->unk_0C = 1;
            D_8001F6A8[D_8001F668 * 2] = idx;
            rn->unk_0C = 1;
            D_8001F6A8[(D_8001F668 * 2) + 1] = nxt;
            D_8001F668 = D_8001F668 + 1;
            break;
          }
        }
        i--;
        d = (d + 2) & 6;
      }
      while (i > 0);
      if (i <= 0)
      {
        j = (idx + 1) % (D_8001F664 * (*((s32 *) D_8001F660)));
        for (i = 0; i < (D_8001F664 * (*((s32 *) D_8001F660))); i++)
        {
          if ((base[j].unk_0C != 0) && (fl[j] > 0))
          {
            break;
          }
          j = j + 1;
          j = j % (D_8001F664 * (*((s32 *) D_8001F660)));
        }

        nxt = j;
      }
      else
      {
        d = (dd + 2) & 7;
        fl[idx] = fl[idx] - 1;
        if (fl[idx] <= 0)
        {
          fl[idx] = -1;
        }
      }
      idx = nxt;
      lim--;
    }
    while (lim >= 0);
    for (i = (D_8001F664 * (*((s32 *) D_8001F660))) - 1; i >= 0; i--)
    {
      q2 = &base[i];
      if ((q2->unk_0C == 0) && (q2->unk_0A != 0))
      {
        func_lo16_8001DC34((s16 *) q2);
      }
    }

    (&D_8001F668)[1] = 0;
    for (i = 0; i < (D_8001F664 * (*((s32 *) D_8001F660))); i++)
    {
      q = &D_800E2970_s[i];
      if ((q->unk_0C == 0) && (q->unk_0A != 0))
      {
        (&D_8001F668)[1] = (&D_8001F668)[1] + 1;
      }
    }

  }
  func_lo16_800176EC();
  func_lo16_80017530();
  func_lo16_8001DE2C();
  return 0;
}
