#ifndef BASE_HPP
#define BASE_HPP

// Tentative names. The vtable pointer (vptr) is at 0x04.
class Object {
public:
    unsigned char dead;         // 1 = its parent deletes it in ProcessInput

    Object() { dead = 0; }
    virtual ~Object() {}
    virtual void ProcessInput();
    virtual void Update();
    virtual void Draw();
};

struct Node {                   // 0x0C bytes, circular doubly linked list
    Object *object;
    Node *next;
    Node *prev;
};

class Base : public Object {    // 0x0C bytes
public:
    Node *children;             // 0x08, sentinel node

    Base();
    virtual ~Base();
    virtual void ProcessInput();
    virtual void Update();
    virtual void Draw();
    Node *Find(Object *child);          // inline helper
    Node *FindChild(Object *child);
    void RemoveChild(Object *child);
    void AddChild(Object *child);
};

#endif
