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
    u8(*cb)[4];
    nr = 0;
    lim = 0x400;
    g = (UnkDngLo16Grid *)D_8008333C;
    r = func_800A6D30();
    if ((r & 0x7F) == 0)
    {
        *(s32 *)D_8001F660 = 2;
    }
    else if ((r & 0x1F) == 0)
    {
        *(s32 *)D_8001F660 = 3;
    }
    else
    {
        *(s32 *)D_8001F660 = 4;
    }
    r = func_800A6D30();
    if ((r & 0x7F) == 0)
    {
        D_8001F664 = 2;
    }
    else if ((r & 0x1F) == 0)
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
    if ((s16)func_800A6DA4(0, 0x200) < 2)
    {
        nr = 1;
    }
    else
    {
        i = 0;
        y = D_8001F664 * *(s32 *)D_8001F660 - 1;
        while (y >= 0)
        {
            fl[i] = (func_800A6D30() & 3) != 0;
            *(s32 *)cnt[i] = 0;
            y--;
            i++;
        }
        for (y = 0; y < D_8001F664; y++)
        {
            for (x = 0; x < *(s32 *)D_8001F660; x++)
            {
                idx = y * *(s32 *)D_8001F660 + x;
                {
                    s8 *pc;
                    pc = &fl[idx];
                    if (*pc > 0)
                    {
                        rx = func_800A6DA4(0, (u16)(0x40 / *(s32 *)D_8001F660 / 2 - 1)) +
                             x * (0x40 / *(s32 *)D_8001F660);
                        ry = func_800A6DA4(0, (u16)(0x40 / D_8001F664 / 2 - 1)) + y * (0x40 / D_8001F664);
                        rw = func_800A6DA4(0, (u16)(0x40 / *(s32 *)D_8001F660 / 2 - 1));
                        rh = func_800A6DA4(0, (u16)(0x40 / D_8001F664 / 2 - 1)) + 5;
                        if (rh < 5)
                        {
                            rh = 5;
                        }
                        if (func_lo16_80017584(rx - 2, ry - 2, rw + 9, rh + 4) == 0)
                        {
                            D_800E2970_s[idx].unk_0A = 1;
                            func_lo16_80017668(rx - 2, ry - 2, rw + 9, rh + 4, (u16)(idx + 1));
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
                            *(s32 *)cnt[idx] += 0x1010101;
                        }
                        else
                        {
                            *pc = 0;
                            cx = x * (0x40 / *(s32 *)D_8001F660) + (func_800A6D30() & 7) + 6;
                            cy = y * (0x40 / D_8001F664) + (func_800A6D30() & 7) + 6;
                            rc = &D_800E2970_s[idx];
                            rc->unk_00 = cx;
                            rc->unk_02 = cy;
                            D_800EA000_s[(cy << g->unk_14) + cx].unk_02 = func_800A6D30() & 0x60;
                        }
                    }
                    else
                    {
                        cx = x * (0x40 / *(s32 *)D_8001F660) + (func_800A6D30() & 7) + 6;
                        cy = y * (0x40 / D_8001F664) + (func_800A6D30() & 7) + 6;
                        rc = &D_800E2970_s[idx];
                        rc->unk_00 = cx;
                        __asm__("");
                        rc->unk_02 = cy;
                        D_800EA000_s[(cy << g->unk_14) + cx].unk_02 = func_800A6D30() & 0x60;
                    }
                }
            }
        }
    }
    func_lo16_80017560();
    D_80081468h[3] = nr;
    if ((s16)nr < 2)
    {
        qd = D_800E2970_s;
        D_80081468h[3] = 1;
        q = qd;
        do
        {
            q->unk_00 = 2;
        } while (0);
        q++;
        q--;
        q->unk_02 = 2;
        pm = &g->unk_16;
        nn = (1 << g->unk_14) - 4;
        mm = (1 << *pm) - 4;
        q->unk_0A = 1;
        q->unk_04 = nn;
        q->unk_06 = mm;
        q->unk_08 = func_800A6D30() & 0x60;
        func_lo16_8001CE44((s16 *)q, 0);
    }
    else
    {
        for (y = 0; y < D_8001F664; y++)
        {
            for (x = 0; x < *(s32 *)D_8001F660; x++)
            {
                idx = y * *(s32 *)D_8001F660 + x;
                if (D_800E2970_s[idx].unk_0A != 0)
                {
                    func_lo16_8001CE44((s16 *)&D_800E2970_s[idx], idx);
                }
            }
        }
        func_lo16_80019A84(0x4000);
        idx = (func_800A6D30() & 0xFFFF) % (D_8001F664 * *(s32 *)D_8001F660);
        d = func_800A6D30() & 6;
        base = D_800E2970_s;
        do
        {
            for (i = 0; i < D_8001F664 * *(s32 *)D_8001F660; i++)
            {
                if (fl[idx] > 0 && base[idx].unk_0A != 0)
                {
                    break;
                }
                idx = idx + 1;
                idx = idx % (D_8001F664 * *(s32 *)D_8001F660);
            }
            if (i >= D_8001F664 * *(s32 *)D_8001F660)
            {
                break;
            }
            y = idx / *(s32 *)D_8001F660;
            i = 4;
            x = idx % *(s32 *)D_8001F660;
            nxt = idx;
            room = &base[idx];
            do
            {
                cb = cnt;
                cc = &cb[idx][d >> 1];
                if (*cc != 0)
                {
                    dd = d;
                    func_lo16_8001A710();
                    nxt = (s16)func_lo16_8001A768(&dd, x, y, fl, cb[0], 1, idx);
                    if (nxt >= 0)
                    {
                        if (func_lo16_8001AC4C(d, dd, idx, nxt, fl) != 0)
                        {
                            return 1;
                        }
                        cn = &cb[nxt][((dd + 4) & 7) >> 1];
                        rn = &base[nxt];
                        *cc = *cc - 1;
                        nr = *cn;
                        *cn = nr - 1;
                        room->unk_0C = 1;
                        D_8001F6A8[D_8001F668 * 2] = idx;
                        rn->unk_0C = 1;
                        D_8001F6A8[D_8001F668 * 2 + 1] = nxt;
                        D_8001F668 = D_8001F668 + 1;
                        break;
                    }
                }
                i--;
                d = (d + 2) & 6;
            } while (i > 0);
            if (i <= 0)
            {
                j = (idx + 1) % (D_8001F664 * *(s32 *)D_8001F660);
                for (i = 0; i < D_8001F664 * *(s32 *)D_8001F660; i++)
                {
                    if (base[j].unk_0C != 0 && fl[j] > 0)
                    {
                        break;
                    }
                    j = j + 1;
                    j = j % (D_8001F664 * *(s32 *)D_8001F660);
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
        } while (lim >= 0);
        for (i = D_8001F664 * *(s32 *)D_8001F660 - 1; i >= 0; i--)
        {
            q2 = &base[i];
            if (q2->unk_0C == 0 && q2->unk_0A != 0)
            {
                func_lo16_8001DC34((s16 *)q2);
            }
        }
        (&D_8001F668)[1] = 0;
        for (i = 0; i < D_8001F664 * *(s32 *)D_8001F660; i++)
        {
            q = &D_800E2970_s[i];
            if (q->unk_0C == 0 && q->unk_0A != 0)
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
