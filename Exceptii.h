#ifndef EXCEPTII_H
#define EXCEPTII_H

#include <exception>
#include <string>

using namespace std;

class InvalidRatingException : public exception {
    string message;
public:
    InvalidRatingException(const string& message = "Rating must be between 1 and 5!")
        : message(message) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

class InvalidEmailException : public exception {
    string message;
public:
    InvalidEmailException(const string& message = "Email address cannot be empty!")
        : message(message) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

class FileException : public exception {
    string message;
public:
    FileException(const string& message = "Error opening or reading the file!")
        : message(message) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

class InvalidGoalException : public exception {
    string message;
public:
    InvalidGoalException(const string& message = "Reading goal cannot be negative!")
        : message(message) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

class DuplicateAccountException : public exception {
    string message;
public:
    DuplicateAccountException(const string& email)
        : message("Error: An account with the email " + email + " already exists!") {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

class AuthenticationException : public exception {
public:
    const char* what() const noexcept override {
        return "Incorrect email or password!";
    }
};

class SelectionOutOfBoundsException : public exception {
public:
    const char* what() const noexcept override {
        return "Invalid selection! Please choose a number from the displayed list.";
    }
};

#endif