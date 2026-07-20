#include "ContactListener.h"

#include "GameObject.h"
#include "GameObjectType.h"

void ContactListener::BeginContact(b2Contact* contact)
{
    //recupero los fixture y body de los dos objetos que hacen contacto
    b2Fixture* fixtureA = contact->GetFixtureA();
    b2Fixture* fixtureB = contact->GetFixtureB();

    b2Body* bodyA = fixtureA->GetBody();
    b2Body* bodyB = fixtureB->GetBody();

    //obtengo puntero al objeto real que contacta con userData
    GameObject* objA = reinterpret_cast<GameObject*>(bodyA->GetUserData().pointer);
    GameObject* objB = reinterpret_cast<GameObject*>(bodyB->GetUserData().pointer);

    if (!objA || !objB)
    {
        return;
    }

    //obtengo los objetos que interactuan - cada uno implementa su logica
    objA->OnBeginContact(objB);
    objB->OnBeginContact(objA);
}

void ContactListener::EndContact(b2Contact* contact)
{
    b2Fixture* fixtureA = contact->GetFixtureA();
    b2Fixture* fixtureB = contact->GetFixtureB();

    b2Body* bodyA = fixtureA->GetBody();
    b2Body* bodyB = fixtureB->GetBody();

    GameObject* objA = reinterpret_cast<GameObject*>(bodyA->GetUserData().pointer);
    GameObject* objB = reinterpret_cast<GameObject*>(bodyB->GetUserData().pointer);

    if (!objA || !objB)
        return;

    objA->OnEndContact(objB);
    objB->OnEndContact(objA);
}