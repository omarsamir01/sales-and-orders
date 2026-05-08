#include "../include/user.h"

bool User::login(const Credentials& credentials) {
    (void)credentials;
    return false;
}

void User::logout() {}

bool User::resetPassword(const std::string& token) {
    (void)token;
    return false;
}

std::ostream& operator<<(std::ostream& os, const User& u) {
    os << "User[" << u.getUserId() << "] " << u.displayRole();
    return os;
}
