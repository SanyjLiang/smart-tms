/*
 Copyright Zero One Star. All rights reserved.
 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at
 http://www.apache.org/licenses/LICENSE-2.0
 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#include "stdafx.h"
#include "BannerService.h"
#include "dao/cg/banner/BannerDAO.h"
#include "service/freedom/FileStorageConfig.h"
#include <stdexcept>

namespace
{
    /*
     * Build the access URL of one carousel image.
     * The base address comes from the nginx server of FastDFS (third-services.yaml),
     * the same source used by the file endpoints, so a stored absolute URL is kept as is.
     */
    std::string buildImageUrl(const std::string& imgKey)
    {
        if (imgKey.empty() || imgKey.rfind("http://", 0) == 0 || imgKey.rfind("https://", 0) == 0)
        {
            return imgKey;
        }
        return "http://" + resolveFastDfsNginxServer() + "/" + imgKey;
    }

    // Convert a decimal text id into the numeric pic id of the response
    v_uint64 parsePicId(const std::string& picId)
    {
        if (picId.empty())
        {
            return 0;
        }
        try
        {
            return static_cast<v_uint64>(std::stoull(picId));
        }
        catch (const std::exception&)
        {
            return 0;
        }
    }
}

BannerListDTO::Wrapper BannerService::listBanners(const BannerQuery::Wrapper& query)
{
    if (!query)
    {
        throw std::invalid_argument("query is required");
    }
    // Absent type falls back to the default carousel type 1, same as the C8 deployment
    const v_int32 type = query->type ? query->type.getValue(1) : 1;
    if (type <= 0)
    {
        throw std::invalid_argument("carousel type must be a positive integer");
    }

    BannerDAO dao;
    auto rows = dao.selectBanners(type);

    auto data = BannerListDTO::createShared();
    for (auto& row : rows)
    {
        auto dto = BannerDTO::createShared();
        dto->picId = parsePicId(row.getPicId());
        dto->title = row.getTitle();
        dto->imageUrl = buildImageUrl(row.getImgKey());
        dto->sequence = row.getSeq();
        data->rows->push_back(dto);
    }
    return data;
}
