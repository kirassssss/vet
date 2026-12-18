#include "pet.h"
#include "cattle.h"
#include "exotic.h"
#include "in_memory_animal_repository.h"
#include "vet_service.h"
#include "vet_error.h"
#include "dto.h"
#include <httplib.h>
#include <nlohmann/json.hpp>
#include <exception>
#include <iostream>
#include <memory>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif
#include <cstdlib>

void seed(VetService& service) {
    service.add(std::make_unique<Pet>(101, "Кот", "Кокос", 3, 'M', 4));
    service.add(std::make_unique<Cattle>(102, "Корова", "BY-4920", 4, 'F', 2));
    service.add(std::make_unique<Exotic>(103, "Паук", "Питер", 1, 'M', 1, 26.0f));
    service.add(std::make_unique<Pet>(104, "Собака", "Стрелка", 6, 'F', 5));
    service.add(std::make_unique<Exotic>(105, "Черепаха", "Донателло", 17, 'M', 2, 28.0f));
}

void send_error(httplib::Response& res, int status,
    const std::string& code, const std::string& message) {
    res.status = status;
    res.set_content(
        nlohmann::json{ { "code", code },{ "message", message } }.dump(),
        "application/json; charset=utf-8");
}

int main() {
    #ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
    #endif

    InMemoryAnimalRepository repo;
    VetService service(repo);
    seed(service);

    httplib::Server server;

    server.set_default_headers({
        { "Access-Control-Allow-Origin", "*" },
        { "Access-Control-Allow-Headers", "Content-Type" },
        { "Access-Control-Allow-Methods", "GET, POST, PATCH, DELETE, OPTIONS" },
    });

    server.Options(R"(/api/.*)", [](const httplib::Request&, httplib::Response& res) {
        res.status = 204;
    });

    server.set_exception_handler(
        [](const httplib::Request&, httplib::Response& res, std::exception_ptr ep) {
            try {
                std::rethrow_exception(ep);
            }
            catch (const ValidationError& e) {
                send_error(res, 400, "VALIDATION", e.what());
            }
            catch (const nlohmann::json::exception& e) {
                send_error(res, 400, "VALIDATION", e.what());
            }
            catch (const NotFoundError& e) {
                send_error(res, 404, "NOT_FOUND", e.what());
            }
            catch (const ConflictError& e) {
                send_error(res, 409, "CONFLICT", e.what());
            }
            catch (const std::exception& e) {
                send_error(res, 500, "INTERNAL", e.what());
            }
        });

    server.Get("/api/animals",
        [&](const httplib::Request&, httplib::Response& res) {
            auto array = nlohmann::json::array();
            for (const auto* animal : service.catalogue()) {
                array.push_back(to_json(*animal));
            }
            res.set_content(array.dump(), "application/json; charset=utf-8");
        });

    server.Get(R"(/api/animals/(\d+))",
        [&](const httplib::Request& req, httplib::Response& res) {
            const int id = std::stoi(req.matches[1]);
            const auto body = to_json(service.get(id));
            res.set_content(body.dump(), "application/json; charset=utf-8");
        });

    int port = 8080;
    if (const char* env_port = std::getenv("PORT")) {
        port = std::stoi(env_port);
    }

    std::cout << port << '\n';
    server.listen("0.0.0.0", port);
}
