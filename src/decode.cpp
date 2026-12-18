// 0x02007960
struct Packed {
    unsigned int v;
};

int Decode(Packed *p)
{
    int r;
    if (*(unsigned char *)p & 0xF0)
        r = p->v >> 8;
    else
        r = (p->v >> 8) - 4;
    return r;
}
