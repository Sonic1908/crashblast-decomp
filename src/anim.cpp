// 0x020015A0. Advances a frame position (8.8 fixed point); returns 1 at the end.
struct Clip {
    int unk0;
    int length;
    int unk8;
    int speed;
};

struct C020015a0 {
    Clip *clip;
    int unk4;
    int pos;
    int Advance();
};

int C020015a0::Advance()
{
    int done = 0;
    pos += clip->speed;
    if ((pos >> 8) >= clip->length) {
        pos = (clip->length - 1) << 8;
        done = 1;
    }
    return done;
}
