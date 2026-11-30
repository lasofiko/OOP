#pragma once

#include <string>
#include <cstddef>
#include <iostream>
class route
{
    std:: string name_;
    double len_;
    double time_;
    static std::size_t cnt_;

    public:
        route(const std::string& name, double len, double time);
        explicit route(double len);
        route(const route&other);
        route(route&& other) noexcept;
        route& operator=(const route& other) = default;
        route& operator=(route&& other) noexcept = default;
        virtual ~route();

        const std::string& getName() const;
        double getLength() const;
        double getTime() const;
        static std:: size_t cnt();

        bool operator<(const route& other) const;
        bool operator==(const route& other) const;

        friend std:: ostream& operator<<(std::ostream& os, const route& route);

};