#pragma once
#include <stdexcept>
#include <string>
#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

class DuplicateProductIDException : public std::runtime_error {
public:
    DuplicateProductIDException(const std::string& msg) : std::runtime_error(msg) {}
};

class CartEmptyException : public std::runtime_error {
public:
    CartEmptyException(const std::string& msg) : std::runtime_error(msg) {}
};

class FileOpenException : public std::runtime_error {
public:
    FileOpenException(const std::string& msg) : std::runtime_error(msg) {}
};

class ProductNotFoundException : public std::runtime_error {
public:
    ProductNotFoundException(const std::string& msg) : std::runtime_error(msg) {}
};
class InvalidOrderAmount : public std::runtime_error {
public:
    InvalidOrderAmount(std::string msg) : std::runtime_error(msg) {}
};
class OutOfStock : public std::logic_error {
public:
    OutOfStock(std::string msg) : std::logic_error(msg) {}
};
class CartOperationError : public std::runtime_error {
public:
    CartOperationError(std::string msg) : std::runtime_error(msg) {}
};
class CartFullException : public runtime_error {
public:
    CartFullException(const string& message) : runtime_error(message) {}
};
class InvalidLogin : public std::invalid_argument {
public:
    InvalidLogin(std::string msg) : std::invalid_argument(msg) {}
};

class ItemNotFoundException : public std::logic_error {
public:
    ItemNotFoundException(string msg) : std::logic_error(msg) {}
};

class InvalidCartIndex : public std::out_of_range {
public:
    InvalidCartIndex(string msg) : std::out_of_range(msg) {}
};
class InvalidProductQuantity : public logic_error {
public:
    InvalidProductQuantity(const string& msg) : logic_error(msg) {}
};
class InvalidProductPrice : public logic_error {
public:
    InvalidProductPrice(const string& msg) : logic_error(msg) {}
};
class NoProductFoundException : public logic_error {
public:
    NoProductFoundException(const string& message)
        : logic_error(message) {
    }
};


#endif // !1



