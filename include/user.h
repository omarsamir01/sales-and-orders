#ifndef USER_H
#define USER_H

#include "auditable_entity.h"
#include "domain_types.h"
#include <ostream>
#include <string>
#include <vector>

enum class UserRole {
    USER,
    ADMIN,
    EMPLOYEE,
    CUSTOMER
};

using Permission = std::string;

struct Credentials {
    std::string email;
    std::string password;
};

class User : public AuditableEntity {
protected:
    std::string        email;
    std::string        passwordHash;
    UserRole           role       = UserRole::USER;
    bool               isActive   = true;
    DateTime           lastLogin;

public:
    User(std::string userId,
         std::string emailAddress,
         DateTime    created,
         UserRole    userRole,
         std::string passwordHash_ = "")
        : AuditableEntity(userId, created, "", "system", "system"),
          email(emailAddress),
          passwordHash(passwordHash_),
          role(userRole) {}

    virtual ~User() = default;

    bool        login(const Credentials& credentials);
    void        logout();
    bool        resetPassword(const std::string& token);

    virtual std::string              displayRole() const   = 0;
    virtual std::vector<Permission>  getPermissions() const = 0;

    virtual std::string toJSON() const override = 0;

    const std::string& getEmail()        const { return email; }
    const std::string& getPasswordHash() const { return passwordHash; }
    UserRole           getRole()         const { return role; }
    bool               getIsActive()    const { return isActive; }
    const DateTime&    getLastLogin()   const { return lastLogin; }
    const std::string& getUserId()       const { return getId(); }

protected:
    void setEmail(std::string v) { email.swap(v); }
    void setPasswordHash(std::string v) { passwordHash.swap(v); }
    void setRole(UserRole r) { role = r; }
    void setActive(bool a) { isActive = a; }
    void setLastLogin(std::string v) { lastLogin.swap(v); }
};

std::ostream& operator<<(std::ostream& os, const User& u);

#endif
