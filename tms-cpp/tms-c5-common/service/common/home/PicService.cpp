/*
 Copyright Zero One Star. All rights reserved.

 @Author: Youmingbigan
 @Date: 2026/11/28

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#include "stdafx.h"
#include "PicService.h"
#include "service/ServiceSupport.h"
#include "service/common/file/FileService.h"
#include "dao/common/home/PicDAO.h"
#include "controller/ApiDeclarativeServicesHelper.h"
#include "URIUtil.h"
#include <sstream>

namespace
{
    std::string queryFileUrl(const std::string& key, const PayloadDTO& payload)
    {
        try
        {
            API_CLIENT_CREATE(client, mapper, SysmanagerApiClient, "sysmanager");
            const auto token = PayloadDTO::getTokenPrefix() + payload.getToken();
            const auto response = client->queryFileUrl(token, URIUtil::urlEncode(key));
            return *SysmanagerApiClient::readData<oatpp::String>(response, mapper);
        }
        catch (const std::exception& error)
        {
            OATPP_LOGW("PicService", "Sysmanager file URL lookup failed: %s", error.what());
            return "";
        }
    }

    std::string firstImageUrl(const std::string& keys, const PayloadDTO& payload)
    {
        std::istringstream input(keys);
        std::string key;
        while (std::getline(input, key, ','))
        {
            const auto start = key.find_first_not_of(" \t\r\n");
            if (start == std::string::npos)
                continue;
            key = key.substr(start, key.find_last_not_of(" \t\r\n") - start + 1);
            if (key.rfind("http://", 0) == 0 || key.rfind("https://", 0) == 0)
                return key;

            auto url = queryFileUrl(key, payload);
            if (url.empty())
                url = FileService().buildUrl(key);
            if (!url.empty())
                return url;
        }
        return "";
    }
}

PicListDTO::Wrapper PicService::queryPicList(const PicQuery::Wrapper& query, const PayloadDTO& payload)
{
    auto result = PicListDTO::createShared();
    service_support::ActorContext actor;
    if (!service_support::resolveActor(payload, actor))
        return result;

    for (const auto& row : PicDAO().queryActive(query->type.getValue(1), actor.enterpriseId))
    {
        auto dto = PicDTO::createShared();
        dto->picId = row.picId;
        dto->title = row.title;
        dto->imageUrl = firstImageUrl(row.imgKey, payload);
        dto->sequence = row.sequence;
        result->rows->push_back(dto);
    }
    return result;
}
