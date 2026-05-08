#ifndef NOTIFIABLE_H
#define NOTIFIABLE_H

#include <string>

class Observer;

class Notifiable {
public:
    virtual ~Notifiable() = default;

    virtual void notify(const std::string& event)     = 0;
    virtual void subscribe(Observer* observer)        = 0;
    virtual void unsubscribe(Observer* observer)      = 0;
};

class Observer {
public:
    virtual ~Observer()          = default;
    virtual void update(const std::string& event) = 0;
};

#endif
