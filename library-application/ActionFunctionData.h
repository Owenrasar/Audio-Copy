#ifndef ACTIONFUNCTIONDATA_H
#define ACTIONFUNCTIONDATA_H

#include <string>
#include <functional>

class ApplicationData; // Forward declaration

class ActionFunctionData {
public:
    using ActionFunctionType = void (*)(ApplicationData&);

private:
    std::string name;
    ActionFunctionType function;
    std::string description;
    int prefix_length;

public:
    // Default constructor
    ActionFunctionData();

    // Constructor without prefix_length (default is 0)
    ActionFunctionData(const std::string& name, const ActionFunctionType& function, const std::string& description);

    // Constructor with prefix_length
    ActionFunctionData(const std::string& name, const ActionFunctionType& function, const std::string& description, int prefix_length);

    // Getters
    const std::string& getName() const;
    ActionFunctionType getFunction() const;
    const std::string& getDescription() const;
    int getPrefixLength() const;

    // Setters
    void setName(const std::string& name);
    void setFunction(ActionFunctionType function);
    void setDescription(const std::string& description);
    void setPrefixLength(int length);
};

#endif // ACTIONFUNCTIONDATA_H
