// 0x020015C8
extern "C" void FUN_02007b74(void *p);
void operator delete(void *p);

class C020015c8 {
public:
    int pad;
    void *res;
    ~C020015c8();
};

C020015c8::~C020015c8()
{
    FUN_02007b74(res);
    res = 0;
}
