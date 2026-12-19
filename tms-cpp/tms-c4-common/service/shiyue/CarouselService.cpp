#include "stdafx.h"
#include "CarouselService.h"
#include "dao/shiyue/CarouselDAO.h"
#include "service/file/FileAccessService.h"

namespace
{
std::string buildImageUrl(const std::string& imgKey)
{
    if (imgKey.empty())
    {
        return "";
    }

    if (imgKey.rfind("http://", 0) == 0 || imgKey.rfind("https://", 0) == 0) return imgKey;
    return FileAccessService::getStorageUrl(imgKey);
}
}

oatpp::List<CarouselDTO::Wrapper> CarouselService::listAll(int type)
{
    auto result = oatpp::List<CarouselDTO::Wrapper>::createShared();

    CarouselDAO dao;
    auto rows = dao.selectEnabledByType(type);

    for (const auto& row : rows)
    {
        if (!row)
        {
            continue;
        }

        auto dto = CarouselDTO::createShared();
        dto->picId = row->getPicId();
        dto->title = row->getTitle();
        dto->imageUrl = buildImageUrl(row->getImgKey());
        dto->sequence = row->getSeq();

        result->push_back(dto);
    }

    return result;
}
