#include "stdafx.h"
#include "WaybillService.h"
#include "../../dao/waybill/WaybillDAO.h"
#include "../../dao/waybill/WaybillVoucherDAO.h"
#include "domain/dto/PayloadDTO.h"
#include "id/SnowFlake.h"
#include "oatpp/parser/json/mapping/ObjectMapper.hpp"
#include <charconv>
#include <iomanip>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <system_error>
#include "SimpleDateTimeFormat.h"

namespace {
    constexpr std::int32_t IN_TRANSIT = 20;
    constexpr double WAYBILL_WEIGHT_LIMIT = 1e17;

    bool usesWaybillWeight(std::int32_t type)
    {
        return type == 1 || type == 2;
    }

    bool exceedsWeightLimit(const oatpp::Float64& weight)
    {
        return weight && *weight >= WAYBILL_WEIGHT_LIMIT;
    }

    std::int64_t parsePositiveId(const std::string& text)
    {
        std::int64_t id = 0;
        const auto* end = text.data() + text.size();
        const auto result = std::from_chars(text.data(), end, id);

        if (result.ec == std::errc{} && result.ptr == end && id > 0) {
            return id;
        }
        return 0;
    }

    bool canEditWaybill(const WaybillDO& waybill, const PayloadDTO& payload)
    {
        const auto userId = parsePositiveId(payload.getId());
        if (userId == 0) {
            return false;
        }
        if (payload.getUserType() == 1) {
            const auto enterpriseId = payload.getEnterpriseId();
            return enterpriseId > 0 && enterpriseId == waybill.getEnterpriseId();
        }
        return payload.getUserType() == 2 && userId == waybill.getDriverId();
    }

    std::string formatDecimal(double value, int precision)
    {
        std::ostringstream output;
        output.imbue(std::locale::classic());
        output << std::fixed << std::setprecision(precision) << value;

        auto text = output.str();
        if (text.front() == '-' && text.find_first_not_of("0.", 1) == std::string::npos) {
            text.erase(0, 1);
        }
        return text;
    }

    struct LoadUnloadFields {
        oatpp::List<oatpp::String> attachment;
        oatpp::List<oatpp::String> sceneAttachment;
        oatpp::List<oatpp::String> poundListAttachment;
        oatpp::String location;
        oatpp::String createTime;
        oatpp::Float64 latitude;
        oatpp::Float64 longitude;
        oatpp::Float64 weight;
    };

    oatpp::List<oatpp::String> readAttachmentList(const oatpp::String& text)
    {
        if (!text) {
            return {};
        }

        auto items = oatpp::List<oatpp::String>::createShared();
        if (text->empty()) {
            return items;
        }

        std::size_t start = 0;
        auto comma = text->find(',');
        while (comma != std::string::npos) {
            items->push_back(text->substr(start, comma - start));
            start = comma + 1;
            comma = text->find(',', start);
        }
        items->push_back(text->substr(start));
        return items;
    }

    oatpp::Float64 readCoordinate(const oatpp::String& text, const char* errorKey)
    {
        if (!text || text->empty()) {
            return {};
        }

        std::istringstream input(*text);
        input.imbue(std::locale::classic());

        double value = 0;
        if (!(input >> std::noskipws >> value) || !input.eof()) {
            throw std::invalid_argument(ZH_WORDS_GETTER(errorKey));
        }

        return oatpp::Float64(value);
    }

    LoadUnloadFields readLoadUnloadFields(const WaybillLoadUnloadAddDTO& dto)
    {
        const LoadUnloadFields fields{
            readAttachmentList(dto.attachment),
            readAttachmentList(dto.sceneAttachment),
            readAttachmentList(dto.poundListAttachment),
            dto.location,
            dto.operateTime,
            readCoordinate(dto.latitude, "waybill.validation.invalid-latitude"),
            readCoordinate(dto.longitude, "waybill.validation.invalid-longitude"),
            dto.poundWeight
        };

        const auto error = waybillValidation::validateLoadUnloadFields(fields);
        if (!error.empty()) {
            throw std::invalid_argument(error);
        }

        return fields;
    }

    template<class DTO>
    void fillVoucherFields(WaybillVoucherDO& data, const DTO& dto)
    {
        ZO_STAR_DOMAIN_DTO_TO_DO(data, dto, Location, location, CreateTime, createTime);

        auto mapper = oatpp::parser::json::mapping::ObjectMapper::createShared();
        data.setAttachment(*mapper->writeToString(dto->attachment));

        if (dto->sceneAttachment) {
            data.setSceneAttachment(*mapper->writeToString(dto->sceneAttachment));
        }
        if (dto->poundListAttachment) {
            data.setPoundListAttachment(*mapper->writeToString(dto->poundListAttachment));
        }
        if (dto->latitude) {
            data.setLatitude(formatDecimal(*dto->latitude, 6));
        }
        if (dto->longitude) {
            data.setLongitude(formatDecimal(*dto->longitude, 6));
        }
    }

    template<class T>
    bool sameField(const std::shared_ptr<T>& current, const std::shared_ptr<T>& patch)
    {
        return !patch || (current && *current == *patch);
    }

    bool sameVoucherFields(const WaybillVoucherDO& current, const WaybillVoucherDO& patch)
    {
        return sameField(current.getAttachmentPtr(), patch.getAttachmentPtr()) &&
            sameField(current.getSceneAttachmentPtr(), patch.getSceneAttachmentPtr()) &&
            sameField(current.getPoundListAttachmentPtr(), patch.getPoundListAttachmentPtr()) &&
            sameField(current.getLocationPtr(), patch.getLocationPtr()) &&
            sameField(current.getLatitudePtr(), patch.getLatitudePtr()) &&
            sameField(current.getLongitudePtr(), patch.getLongitudePtr()) &&
            sameField(current.getCreateTimePtr(), patch.getCreateTimePtr());
    }

    struct SavedWaybillWeight {
        oatpp::Float64 value;
        bool changed = false;
    };

    SavedWaybillWeight saveWeight(
        WaybillVoucherDAO& dao, const WaybillDO& waybill,
        std::int32_t type, const oatpp::Float64& weight)
    {
        if (!usesWaybillWeight(type)) {
            return {};
        }

        const auto current = type == 1 ? waybill.getLoadPoundListQuantityPtr()
            : waybill.getUnloadPoundListQuantityPtr();
        if (!weight && !current) {
            return {};
        }

        const auto value = weight ? formatDecimal(*weight, 3) : *current;
        const bool changed = weight && (!current || *current != value);

        if (changed) {
            WaybillDO patch;
            patch.setWaybillId(waybill.getWaybillId());

            if (type == 1) {
                patch.setLoadPoundListQuantity(value);
            }
            else {
                patch.setUnloadPoundListQuantity(value);
            }

            if (dao.update(patch) != 1) {
                throw std::runtime_error("Failed to update waybill weight.");
            }
        }

        std::istringstream input(value);
        input.imbue(std::locale::classic());
        double savedWeight = 0;
        if (!(input >> savedWeight)) {
            throw std::runtime_error("Invalid stored waybill weight.");
        }

        return { oatpp::Float64(savedWeight), changed };
    }

    WaybillLoadUnloadVO::Wrapper makeLoadUnloadVO(
        const WaybillDO& waybill,
        const WaybillVoucherDO& voucher,
        std::int32_t type,
        const oatpp::Float64& weight,
        const WaybillLoadUnloadAddDTO& dto)
    {
        auto result = WaybillLoadUnloadVO::createShared();

        result->voucherId = static_cast<std::uint64_t>(voucher.getWaybillVoucherId());
        result->waybillId = static_cast<std::uint64_t>(waybill.getWaybillId());
        result->type = type;
        result->location = dto.location.getValue("");
        result->longitude = dto.longitude.getValue("");
        result->latitude = dto.latitude.getValue("");
        result->attachment = dto.attachment;
        result->sceneAttachment = dto.sceneAttachment.getValue("");
        result->poundListAttachment = dto.poundListAttachment.getValue("");
        result->poundWeight = weight;
        result->operateTime = voucher.getCreateTime();

        return result;
    }

    template<class Dao, class Work>
    auto withTransaction(Dao& dao, Work work) -> decltype(work())
    {
        auto* connection = dao.getSqlSession()->getConnection();
        if (!connection) {
            throw std::runtime_error("Database connection is unavailable.");
        }

        connection->setAutoCommit(false);
        try {
            auto result = work();
            if (result) {
                connection->commit();
            }
            else {
                connection->rollback();
            }
            connection->setAutoCommit(true);
            return result;
        }
        catch (...) {
            try {
                connection->rollback();
                connection->setAutoCommit(true);
            }
            catch (...) {
                connection->close();
            }
            throw;
        }
    }
}

std::optional<LoadUnloadWriteResult> WaybillService::addLoadUnload(
    const WaybillLoadUnloadAddDTO::Wrapper& dto,
    const PayloadDTO& payload, std::string& error)
{
    const auto fields = readLoadUnloadFields(*dto.get());

    const auto waybillId = static_cast<std::int64_t>(*dto->waybillId);
    const auto type = *dto->type;

    if (usesWaybillWeight(type) && exceedsWeightLimit(fields.weight)) {
        error = ZH_WORDS_GETTER("waybill.validation.weight-out-of-range");
        return std::nullopt;
    }

    WaybillVoucherDAO dao;
    return withTransaction(dao, [&]() -> std::optional<LoadUnloadWriteResult> {
        const auto waybill = dao.lockWaybillById(waybillId);
        if (!waybill || !canEditWaybill(*waybill, payload)) {
            error = ZH_WORDS_GETTER("waybill.validation.waybill-unavailable");
            return std::nullopt;
        }
        if (waybill->getWaybillStatus() != IN_TRANSIT) {
            error = ZH_WORDS_GETTER("waybill.validation.add-requires-in-transit");
            return std::nullopt;
        }
        if (dao.exists(waybill->getWaybillId(), type)) {
            error = ZH_WORDS_GETTER("waybill.validation.duplicate-load-type");
            return std::nullopt;
        }

        WaybillVoucherDO data;
        fillVoucherFields(data, &fields);
        data.setWaybillVoucherId(
            static_cast<std::int64_t>(SnowFlake::getInstance()->nextId()));
        data.setWaybillId(waybill->getWaybillId());
        data.setType(type);
        data.setCreateUserId(parsePositiveId(payload.getId()));
        data.setCreateUserName(payload.getUsername());
        data.setCreateUserType(payload.getUserType());
        data.setCreateUserTypeDesc(payload.getUserTypeDesc());

        if (dao.insert(data) != 1) {
            throw std::runtime_error("Failed to insert waybill voucher.");
        }

        const bool isLoad = type == 1 || type == 101;
        const auto createTime = data.getCreateTime();
        const auto currentTime = isLoad ? waybill->getLoadTimePtr()
            : waybill->getUnloadTimePtr();

        if (!currentTime || *currentTime != createTime) {
            WaybillDO timePatch;
            timePatch.setWaybillId(waybill->getWaybillId());

            if (isLoad) {
                timePatch.setLoadTime(createTime);
            }
            else {
                timePatch.setUnloadTime(createTime);
            }

            if (dao.update(timePatch) != 1) {
                throw std::runtime_error("Failed to update waybill load/unload time.");
            }
        }

        const auto weight = saveWeight(dao, *waybill, type, fields.weight);
        return LoadUnloadWriteResult{
            makeLoadUnloadVO(*waybill, data, type, weight.value, *dto.get()),
            waybill->getWaybillId(),
            true
        };
    });
}

std::optional<LoadUnloadWriteResult> WaybillService::modifyLoadUnload(
    const WaybillLoadUnloadModifyDTO::Wrapper& dto,
    const PayloadDTO& payload, std::string& error)
{
    const auto fields = readLoadUnloadFields(*dto.get());
    const auto voucherId = static_cast<std::int64_t>(*dto->voucherId);
    const auto waybillId = static_cast<std::int64_t>(*dto->waybillId);
    WaybillVoucherDAO dao;

    return withTransaction(dao, [&]() -> std::optional<LoadUnloadWriteResult> {
        const auto waybill = dao.lockWaybillByVoucherId(voucherId);
        if (!waybill || !canEditWaybill(*waybill, payload)) {
            error = ZH_WORDS_GETTER("waybill.validation.voucher-unavailable");
            return std::nullopt;
        }
        if (waybill->getWaybillId() != waybillId) {
            throw std::invalid_argument(
                ZH_WORDS_GETTER("waybill.validation.voucher-waybill-mismatch"));
        }
        if (waybill->getWaybillStatus() != IN_TRANSIT) {
            error = ZH_WORDS_GETTER("waybill.validation.modify-requires-in-transit");
            return std::nullopt;
        }

        const auto current = dao.selectById(voucherId);
        if (!current || !current->getWaybillIdPtr() || !current->getTypePtr() ||
            current->getWaybillId() != waybill->getWaybillId()) {
            error = ZH_WORDS_GETTER("waybill.validation.voucher-invalidated");
            return std::nullopt;
        }

        const auto type = current->getType();
        if (fields.weight && !usesWaybillWeight(type)) {
            error = ZH_WORDS_GETTER("waybill.validation.weight-unsupported");
            return std::nullopt;
        }
        if (exceedsWeightLimit(fields.weight)) {
            error = ZH_WORDS_GETTER("waybill.validation.weight-out-of-range");
            return std::nullopt;
        }

        WaybillVoucherDO patch;
        patch.setWaybillVoucherId(voucherId);
        fillVoucherFields(patch, &fields);

        const bool voucherChanged = !sameVoucherFields(*current, patch);
        if (voucherChanged && dao.update(patch) != 1) {
            throw std::runtime_error("Failed to update waybill voucher.");
        }

        const auto weight = saveWeight(dao, *waybill, type, fields.weight);
        return LoadUnloadWriteResult{
            makeLoadUnloadVO(*waybill, patch, type, weight.value, *dto.get()),
            waybill->getWaybillId(),
            voucherChanged || weight.changed
        };
        });
}

std::optional<LeadSealUpdateResult> WaybillService::modifyLeadSeal(
    const WaybillSealDTO::Wrapper& dto, std::string& error)
{
    const auto waybillId = static_cast<std::int64_t>(*dto->waybillId);
    const std::string newSealNumber = *dto->leadSealNumber;
    const auto& previousSealNumber = dto->previousLeadSealNumber;
    WaybillDAO dao;

    return withTransaction(dao, [&]() -> std::optional<LeadSealUpdateResult> {
        const auto waybill = dao.selectByIdForUpdate(waybillId);
        if (!waybill) {
            error = ZH_WORDS_GETTER("waybill.validation.waybill-not-found");
            return std::nullopt;
        }

        const auto oldSealNumber = waybill->getLeadSealNumberPtr();
        if (previousSealNumber && !previousSealNumber->empty() &&
            (!oldSealNumber || *oldSealNumber != *previousSealNumber)) {
            error = ZH_WORDS_GETTER("waybill.validation.lead-seal-changed");
            return std::nullopt;
        }

        LeadSealUpdateResult result{
    waybillId, std::nullopt, newSealNumber, true,
    SimpleDateTimeFormat::format()
        };

        if (oldSealNumber) {
            result.oldSealNumber = *oldSealNumber;
            result.changed = *oldSealNumber != newSealNumber;
        }

        const int affectedRows = dao.updateLeadSeal(
            waybillId, newSealNumber, result.updateTime);

        if (affectedRows != 1 && (result.changed || affectedRows != 0)) {
            throw std::runtime_error("Failed to update lead seal number.");
        }

        return result;
        });
}