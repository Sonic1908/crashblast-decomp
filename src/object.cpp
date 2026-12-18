// 0x02003A24. Object is declared here with out-of-line methods; in base.hpp the
// constructor and destructor are inline so that Base matches.
class Object {
public:
    unsigned char dead;

    Object();
    virtual ~Object();
    virtual void ProcessInput();
    virtual void Update();
    virtual void Draw();
    unsigned char IsDead();
    void Kill();
};

void Object::Draw() {}
void Object::Update() {}
void Object::ProcessInput() {}
Object::~Object() {}
Object::Object() { dead = 0; }
unsigned char Object::IsDead() { return dead; }
void Object::Kill() { dead = 1; }
