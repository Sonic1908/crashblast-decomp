#include "base.hpp"

void Base::Draw()           // 0x02003860
{
    for (Node *n = children->next; n != children; n = n->next)
        n->object->Draw();
}

void Base::Update()         // 0x0200388C
{
    for (Node *n = children->next; n != children; n = n->next)
        n->object->Update();
}

void Base::ProcessInput()               // 0x020038B8
{
    Node *n = children->next;
    while (n != children) {
        if (!n->object->dead)
            n->object->ProcessInput();
        if (n->object->dead) {
            n->prev->next = n->next;
            n->next->prev = n->prev;
            Node *cur = n;
            n = n->next;
            delete cur->object;
            delete cur;
        } else {
            n = n->next;
        }
    }
}

inline Node *Base::Find(Object *child)
{
    for (Node *n = children->next; n != children; n = n->next)
        if (n->object == child)
            return n;
    return 0;
}

void Base::RemoveChild(Object *child)   // 0x02003920
{
    Node *n = Find(child);
    if (n) {
        n->prev->next = n->next;
        n->next->prev = n->prev;
        delete n;
    }
}

Node *Base::FindChild(Object *child)    // 0x02003954
{
    return Find(child);
}

void Base::AddChild(Object *child)      // 0x02003978
{
    Node *n = new Node;
    n->object = child;
    n->next = children;
    n->prev = children->prev;
    n->prev->next = n;
    children->prev = n;
}

Base::~Base()                           // 0x0200399C
{
    Node *n = children->next;
    while (n != children) {
        Node *cur = n;
        n = n->next;
        delete cur->object;
        delete cur;
    }
    delete n;
}

Base::Base()                            // 0x020039FC
{
    children = new Node;
    children->object = 0;
    children->next = children->prev = children;
}
