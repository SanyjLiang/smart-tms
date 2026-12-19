#include "stdafx.h"
#include "DictValueService.h"
#include "dao/an/DictValueDAO.h"
#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <string>

oatpp::List<ListDictNameDTO::Wrapper> DictValueService::listNames(
    const ListDictNameQuery::Wrapper& query)
{
    if (!query)
    {
        throw std::invalid_argument("dict name query is required");
    }

    const std::string keyCode = query->dictKeyCode.getValue("");
    if (keyCode.empty())
    {
        throw std::invalid_argument("dictKeyCode is required");
    }
    if (keyCode.size() > 50)
    {
        throw std::invalid_argument("dictKeyCode must be at most 50 characters");
    }

    const std::string keyword = query->keyword.getValue("");
    // Count the UTF-8 characters, one Chinese character takes three bytes
    const auto charCount = [](const std::string& text)
    {
        return std::count_if(text.begin(), text.end(),
            [](unsigned char ch) { return (ch & 0xc0) != 0x80; });
    };
    if (charCount(keyword) > 50)
    {
        throw std::invalid_argument("keyword must be at most 50 characters");
    }

    DictValueDAO dao;
    auto rows = dao.selectByKeyCode(keyCode, keyword);

    auto list = oatpp::List<ListDictNameDTO::Wrapper>::createShared();
    for (auto& row : rows)
    {
        auto dto = ListDictNameDTO::createShared();
        dto->dictValueId = static_cast<std::uint64_t>(row.getDictValueId());
        dto->valueCode = row.getValueCode();
        dto->valueName = row.getValueName();
        dto->sort = row.getSort();
        list->push_back(dto);
    }
    return list;
}
