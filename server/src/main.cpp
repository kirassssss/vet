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
#include <windows.h>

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
    SetConsoleOutputCP(CP_UTF8);

    InMemoryAnimalRepository repo;
    VetService service(repo);
    seed(service);

    httplib::Server server;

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

    std::cout << "http://127.0.0";
    server.listen("127.0.0.1", 8080);
}
