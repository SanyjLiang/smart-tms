#include "stdafx.h"
#include "listDictName.h"
#include "Message.h"
#include "../../service/an/DictValueService.h"
#include "oatpp/web/protocol/http/Http.hpp"
#include <exception>
#include <iostream>
#include <stdexcept>

DictNameListJsonVO::Wrapper DictController::execQueryDictValues(
    const ListDictNameQuery::Wrapper& query)
{
    OATPP_ASSERT_HTTP(query, oatpp::web::protocol::http::Status::CODE_400,
        "query is required");

    try
    {
        auto list = DictValueService().listNames(query);
        auto vo = DictNameListJsonVO::createShared();
        vo->success(list);
        return vo;
    }
    catch (const std::invalid_argument& error)
    {
        // Validation and business rule errors are reported with the reason
        throw oatpp::web::protocol::http::HttpError(
            oatpp::web::protocol::http::Status::CODE_400, error.what());
    }
    catch (const std::exception& error)
    {
        std::cerr << "Dictionary name query failed: " << error.what() << '\n';
        throw oatpp::web::protocol::http::HttpError(
            oatpp::web::protocol::http::Status::CODE_500,
            "dictionary name query failed");
    }
}
