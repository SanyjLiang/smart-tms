#pragma once

#ifndef _ROUTER_
#define _ROUTER_
#include "oatpp/web/server/api/Endpoint.hpp"
#include "oatpp/web/server/HttpRouter.hpp"
using namespace oatpp::web::server;
using namespace oatpp::web::server::api;

/**
 * Frontend route binding for the server.
 * Defines the mapping between frontend access paths and backend API endpoints.
 * Swagger UI is available at: http://localhost:8090/swagger/ui
 */
class Router
{
private:
	// Documentation access endpoint
	Endpoints* docEndpoints;
	// Router instance
	HttpRouter* router;
public:
	// Constructor
	Router(Endpoints* docEndpoints, HttpRouter* router);
	// Initialize routing
	void initRouter();
};

#endif // !_ROUTER_
