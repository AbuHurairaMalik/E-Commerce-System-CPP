#pragma once
#ifndef AUTHSYSTEM_H
#define AUTHSYSTEM_H
#include"User.h"
#include<string>

class AuthSystem {
public:
	static User* Login();
	static void Register();
};





#endif // !AUTHSYSTEM_H


