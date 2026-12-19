#include "stdafx.h"
#include "VehicleService.h"

#include "dao/vehicle/VehicleAttachmentDAO.h"
#include "dao/vehicle/VehicleDAO.h"
#include "dao/vehicle/VehicleDetailDAO.h"
#include "service/ServiceException.h"
#include "SimpleDateTimeFormat.h"

#include <algorithm>
#include <cstdlib>
#include <string>
#include <vector>

// 车辆修改 Service 负责把 HTTP DTO 转换成 VehicleDO，再交给 VehicleDAO 执行动态更新。
// 本轮已确认不做权限码判断，只校验登录用户、企业身份和 t_vehicle.enterprise_id 企业隔离。
namespace
{
    // oatpp 字符串可能为空，统一转成 std::string，避免反复处理包装类型。
    std::string readString(const oatpp::String& value)
    {
        return value ? value.getValue("") : std::string();
    }

    // JWT 中的用户 ID 是字符串。解析失败或不是正整数时，认为登录身份不可用。
    bool parseUserId(const PayloadDTO& payload, int64_t& userId)
    {
        try
        {
            userId = std::stoll(payload.getId());
            return userId > 0;
        }
        catch (...)
        {
            userId = 0;
            return false;
        }
    }

    // 从固定格式的日期字符串中读取一段十进制数字。
    // 例如从 "2026-12-31 00:00:00" 中读取年份、月份、日期、时分秒。
    bool parseNumber(
        const std::string& text,
        size_t position,
        size_t length,
        int& value)
    {
        if (position + length > text.size())
        {
            return false;
        }

        int result = 0;
        for (size_t index = position; index < position + length; ++index)
        {
            const char ch = text[index];
            if (ch < '0' || ch > '9')
            {
                return false;
            }
            result = result * 10 + (ch - '0');
        }
        value = result;
        return true;
    }

    // 判断闰年，用于校验 2 月 29 日这类合法日期。
    bool isLeapYear(int year)
    {
        return (year % 4 == 0 && year % 100 != 0) ||
            year % 400 == 0;
    }

    // 校验年月日范围，避免把 2026-02-30 这类不存在的日期交给数据库。
    bool isValidDateParts(int year, int month, int day)
    {
        static const int DAYS[] = {
            31, 28, 31, 30, 31, 30,
            31, 31, 30, 31, 30, 31
        };

        if (year < 1000 || year > 9999 ||
            month < 1 || month > 12 ||
            day < 1)
        {
            return false;
        }

        int maxDay = DAYS[month - 1];
        if (month == 2 && isLeapYear(year))
        {
            maxDay = 29;
        }
        return day <= maxDay;
    }

    // 把前端可能传来的日期格式统一为 MySQL datetime 可绑定的格式。
    // 支持:
    //   YYYY-MM-DD
    //   YYYY-MM-DD HH:mm:ss
    //   YYYY-MM-DDTHH:mm:ss
    // 返回空字符串表示格式或日期值非法。
    std::string normalizeDateTime(const oatpp::String& value)
    {
        std::string text = readString(value);
        if (text.size() == 10)
        {
            text += " 00:00:00";
        }
        else if (text.size() == 19 && text[10] == 'T')
        {
            text[10] = ' ';
        }

        if (text.size() != 19 ||
            text[4] != '-' || text[7] != '-' ||
            text[10] != ':' || text[13] != ':' ||
            text[16] != ':')
        {
            return "";
        }

        int year = 0;
        int month = 0;
        int day = 0;
        int hour = 0;
        int minute = 0;
        int second = 0;
        if (!parseNumber(text, 0, 4, year) ||
            !parseNumber(text, 5, 2, month) ||
            !parseNumber(text, 8, 2, day) ||
            !parseNumber(text, 11, 2, hour) ||
            !parseNumber(text, 14, 2, minute) ||
            !parseNumber(text, 17, 2, second) ||
            !isValidDateParts(year, month, day) ||
            hour < 0 || hour > 23 ||
            minute < 0 || minute > 59 ||
            second < 0 || second > 59)
        {
            return "";
        }

        return text;
    }

    // 车辆附件列按约定保存文件 ID 的十进制字符串。
    // 0 表示清空附件，因此转换为空字符串，而不是写成 "0"。
    std::string attachmentValue(int64_t fileId)
    {
        return fileId == 0
            ? std::string()
            : std::to_string(fileId);
    }

    // 收集本次请求需要校验的附件 ID。
    // 0 表示清空附件，不查询；重复 ID 只保留一次，最多校验四个文件。
    void appendAttachmentId(
        std::vector<int64_t>& attachmentIds,
        const oatpp::Int64& fileId)
    {
        if (!fileId)
        {
            return;
        }

        const int64_t value = fileId.getValue(0);
        if (value <= 0 ||
            std::find(
                attachmentIds.begin(),
                attachmentIds.end(),
                value) != attachmentIds.end())
        {
            return;
        }
        attachmentIds.push_back(value);
    }

    // 统一生成日期格式错误，避免每个日期字段重复拼接提示文本。
    BusinessError dateError(const char* fieldName)
    {
        return {
            BusinessCode::INVALID_PARAM,
            std::string(fieldName) + "格式无效，应为YYYY-MM-DD或YYYY-MM-DD HH:mm:ss。"
        };
    }
}

OperationResult VehicleService::modifyVehicle(
    const VehicleModifyDTO::Wrapper& dto,
    const PayloadDTO& payload)
{
    OperationResult result;

    // Controller 已经做过 DTO 校验，但 Service 仍做基础防御，
    // 保证其他调用方直接调用 Service 时不会产生无效主键 SQL。
    if (!dto || !dto->vehicleId || dto->vehicleId.getValue(0) <= 0)
    {
        result.error = {
            BusinessCode::INVALID_PARAM,
            "车辆ID无效。"
        };
        return result;
    }

    // 当前企业 ID 来自 JWT。它是企业隔离的唯一条件，本轮不关联 t_vehicle_enterprise。
    const int64_t enterpriseId = payload.getEnterpriseId();
    int64_t operatorId = 0;
    if (enterpriseId <= 0 || !parseUserId(payload, operatorId))
    {
        result.error = {
            BusinessCode::UNAUTHORIZED,
            "用户身份或企业身份无效。"
        };
        return result;
    }

    const int64_t vehicleId = dto->vehicleId.getValue(0);
    // 先确认车辆属于当前企业且未软删除。
    // 查询不到时不区分“不存在”“已删除”“其他企业”，统一返回 NOT_FOUND。
    VehicleDAO dao;
    if (!dao.selectById(vehicleId, enterpriseId))
    {
        result.error = {
            BusinessCode::NOT_FOUND,
            "车辆不存在或已删除。"
        };
        return result;
    }

    // 车辆附件列保存的是 t_file.file_id。
    // 四个附件 ID 在更新车辆前统一检查，避免把不存在的文件 ID 写入车辆。
    std::vector<int64_t> attachmentIds;
    appendAttachmentId(
        attachmentIds,
        dto->drivingLicenseAttachmentFileId);
    appendAttachmentId(
        attachmentIds,
        dto->drivingLicenseCopyAttachmentFileId);
    appendAttachmentId(
        attachmentIds,
        dto->roadTransportCertificateAttachmentFileId);
    appendAttachmentId(
        attachmentIds,
        dto->relyEnterpriseAttachmentFileId);

    VehicleAttachmentDAO attachmentDao;
    for (int64_t attachmentId : attachmentIds)
    {
        if (!attachmentDao.existsFile(attachmentId))
        {
            result.error = {
                BusinessCode::NOT_FOUND,
                "附件文件不存在或已失效。"
            };
            return result;
        }
    }

    // 只有请求确实传了车牌才检查重复。
    // 排除当前车辆自己，避免保留原车牌时误报冲突。
    const std::string vehicleNumber = readString(dto->vehicleNumber);
    if (dto->vehicleNumber &&
        dao.existsByVehicleNumber(
            vehicleNumber,
            enterpriseId,
            vehicleId))
    {
        result.error = {
            BusinessCode::CONFLICT,
            "当前企业车牌号已存在。"
        };
        return result;
    }

    // 构建动态更新对象。
    // DO 中未赋值的字段是空指针，DAO 会跳过这些列，因此不会覆盖数据库原值。
    VehicleDO data;
    data.setVehicleId(vehicleId);

    // 以下按 DTO 是否传入字段逐项复制。
    // 这里的“是否传入”必须看 DTO 包装对象是否为空，
    // 不能用字符串是否为空来判断，因为空字符串可能是用户明确要求清空。
    if (dto->businessMode)
        data.setBusinessMode(dto->businessMode.getValue(0));
    if (dto->shorthand)
        data.setShorthand(readString(dto->shorthand));
    if (dto->vehicleNumber)
        data.setVehicleNumber(vehicleNumber);
    if (dto->province)
        data.setProvince(dto->province.getValue(0));
    if (dto->provinceName)
        data.setProvinceName(readString(dto->provinceName));
    if (dto->city)
        data.setCity(dto->city.getValue(0));
    if (dto->cityName)
        data.setCityName(readString(dto->cityName));
    if (dto->district)
        data.setDistrict(dto->district.getValue(0));
    if (dto->districtName)
        data.setDistrictName(readString(dto->districtName));

    if (dto->vehiclePlateColorCode)
        data.setVehiclePlateColorCode(
            dto->vehiclePlateColorCode.getValue(0));
    if (dto->vehicleType)
        data.setVehicleType(readString(dto->vehicleType));
    if (dto->grossMass)
        data.setGrossMass(dto->grossMass.getValue(0));
    if (dto->vehicleTonnage)
        data.setVehicleTonnage(dto->vehicleTonnage.getValue(0));
    if (dto->curbWeight)
        data.setCurbWeight(dto->curbWeight.getValue(0));
    if (dto->tractionWeight)
        data.setTractionWeight(dto->tractionWeight.getValue(0));
    if (dto->gabarite)
        data.setGabarite(readString(dto->gabarite));
    if (dto->owner)
        data.setOwner(readString(dto->owner));
    if (dto->ownerType)
        data.setOwnerType(dto->ownerType.getValue(0));
    if (dto->vin)
        data.setVin(readString(dto->vin));
    if (dto->licenseNo)
        data.setLicenseNo(readString(dto->licenseNo));
    if (dto->nature)
        data.setNature(readString(dto->nature));
    if (dto->engineNumber)
        data.setEngineNumber(readString(dto->engineNumber));
    if (dto->registrationCertificateNo)
        data.setRegistrationCertificateNo(
            readString(dto->registrationCertificateNo));
    if (dto->vehicleEnergyType)
        data.setVehicleEnergyType(readString(dto->vehicleEnergyType));

    if (dto->bracketId)
        data.setBracketId(dto->bracketId.getValue(0));
    // 附件字段只接收文件 ID，由 Service 转换为字符串写入对应附件列。
    if (dto->drivingLicenseAttachmentFileId)
        data.setDrivingLicenseAttachment(
            attachmentValue(dto->drivingLicenseAttachmentFileId.getValue(0)));
    if (dto->issuingOrganizations)
        data.setIssuingOrganizations(readString(dto->issuingOrganizations));
    // 日期字段先规范化再写入。
    // 如果格式非法，直接终止，不把部分字段更新写入数据库。
    if (dto->registerDate)
    {
        const std::string value = normalizeDateTime(dto->registerDate);
        if (value.empty())
        {
            result.error = dateError("行驶证注册日期");
            return result;
        }
        data.setRegisterDate(value);
    }
    if (dto->issueDate)
    {
        const std::string value = normalizeDateTime(dto->issueDate);
        if (value.empty())
        {
            result.error = dateError("行驶证发证日期");
            return result;
        }
        data.setIssueDate(value);
    }
    if (dto->drivingLicenseExpireDate)
    {
        const std::string value =
            normalizeDateTime(dto->drivingLicenseExpireDate);
        if (value.empty())
        {
            result.error = dateError("行驶证到期日期");
            return result;
        }
        data.setExpireDate(value);
    }
    if (dto->drivingLicenseCopyAttachmentFileId)
        data.setDrivingLicenseEctypeAttachment(
            attachmentValue(dto->drivingLicenseCopyAttachmentFileId.getValue(0)));

    // 道路运输证信息。
    if (dto->roadTransportCertificateNumber)
        data.setRoadTransportCertificateNumber(
            readString(dto->roadTransportCertificateNumber));
    if (dto->roadTransportCertificateAttachmentFileId)
        data.setRoadTransportCertificateAttachment(
            attachmentValue(
                dto->roadTransportCertificateAttachmentFileId.getValue(0)));
    if (dto->roadTransportBusinessLicenseNumber)
        data.setRoadTransportBusinessLicenseNumber(
            readString(dto->roadTransportBusinessLicenseNumber));
    if (dto->roadTransportCertificateStartDate)
    {
        const std::string value =
            normalizeDateTime(dto->roadTransportCertificateStartDate);
        if (value.empty())
        {
            result.error = dateError("道路运输证有效期开始日期");
            return result;
        }
        data.setRoadTransportCertificateStartDate(value);
    }
    if (dto->roadTransportCertificateExpireDate)
    {
        const std::string value =
            normalizeDateTime(dto->roadTransportCertificateExpireDate);
        if (value.empty())
        {
            result.error = dateError("道路运输证有效期结束日期");
            return result;
        }
        data.setRoadTransportCertificateExpireDate(value);
    }
    if (dto->vehicleAuditExpireDate)
    {
        const std::string value =
            normalizeDateTime(dto->vehicleAuditExpireDate);
        if (value.empty())
        {
            result.error = dateError("车辆审验到期时间");
            return result;
        }
        data.setVehicleAuditExpireDate(value);
    }

    // 挂靠企业信息。
    // 原型里只要求维护协议附件和到期时间；其他挂靠企业列当前 DTO 未提供，
    // 因此不要擅自生成空值覆盖已有数据。
    if (dto->relyEnterpriseName)
        data.setRelyEnterpriseName(readString(dto->relyEnterpriseName));
    if (dto->relyEnterpriseAttachmentFileId)
        data.setRelyEnterpriseAttachment(
            attachmentValue(dto->relyEnterpriseAttachmentFileId.getValue(0)));
    if (dto->relyEnterpriseExpireDate)
    {
        const std::string value =
            normalizeDateTime(dto->relyEnterpriseExpireDate);
        if (value.empty())
        {
            result.error = dateError("挂靠协议到期时间");
            return result;
        }
        data.setRelyEnterpriseExpireDate(value);
    }

    // 负责人、品牌型号和车主收款信息。
    // 绑定司机不是 managerId，本轮不在这里维护司机关系。
    if (dto->managerId)
        data.setManagerId(dto->managerId.getValue(0));
    if (dto->model)
        data.setModel(readString(dto->model));
    if (dto->receiveUserName)
        data.setReceiveUserName(readString(dto->receiveUserName));
    if (dto->receiveBankName)
        data.setReceiveBankName(readString(dto->receiveBankName));
    if (dto->receiveBankNo)
        data.setReceiveBankNo(readString(dto->receiveBankNo));
    if (dto->remark)
        data.setRemark(readString(dto->remark));

    // 更新审计字段。审核状态、审核备注、删除状态和创建人字段不在这里赋值，
    // DAO 也不会把它们加入 UPDATE SET。
    data.setUpdateUserId(operatorId);
    data.setUpdateUserName(payload.getUsername());
    data.setUpdateTime(SimpleDateTimeFormat::format());

    // 更新前已经确认车辆存在，所以返回 0 不能再解释成车辆不存在。
    // 它可能表示数据与原值完全相同，也可能表示数据库执行失败。
    if (dao.updateVehicle(data, enterpriseId) != 1)
    {
        result.error = {
            BusinessCode::INVALID_STATUS,
            "车辆未发生更新或保存失败，请检查请求数据后重试。"
        };
        return result;
    }

    result.success = true;
    return result;
}

VehicleDetailDTO::Wrapper VehicleService::getById(int64_t vehicleId, const PayloadDTO& actor)
{
    if (actor.getUserType() != 1 || actor.getEnterpriseId() <= 0)
        throw ServiceException(ServiceErrorCode::Forbidden, ZH_WORDS_GETTER("platform.employee"));
    if (vehicleId <= 0)
        throw ServiceException(ServiceErrorCode::InvalidArgument, ZH_WORDS_GETTER("platform.invalid-id"));

    auto vehicle = VehicleDetailDAO().selectById(vehicleId, actor.getEnterpriseId());
    if (!vehicle)
        throw ServiceException(ServiceErrorCode::NotFound, ZH_WORDS_GETTER("platform.vehicle-missing"));
    return vehicle;
}

VehiclePageDTO::Wrapper VehicleService::queryAll(
    const VehicleQuery::Wrapper& query ,
    int64_t enterpriseId)
{
    auto page = VehiclePageDTO::createShared();
    page->pageIndex = query->pageIndex;
    page->pageSize = query->pageSize;

    VehicleDAO dao;

    const uint64_t total = dao.count(query , enterpriseId);
    page->total = static_cast<v_int64>(total);

    const uint64_t size = query->pageSize.getValue(10);
    page->pages = total == 0
        ? 0
        : static_cast<v_int64>((total + size - 1) / size);

    if(total > 0)
    {
        for(const auto& row : dao.selectWithPage(query , enterpriseId))
        {
            auto dto = VehicleListDTO::createShared();
            dto->vehicleId = std::to_string(row.vehicleId);
            dto->vehicleNumber = row.vehicleNumber;
            dto->vehicleType = row.vehicleType;
            dto->businessMode = row.businessMode;
            dto->ownerType = row.ownerType;
            dto->auditStatus = row.auditStatus;
            dto->disabledFlag = row.disabledFlag != 0;
            dto->bracketNo = row.bracketNo;
            dto->driverNames = row.driverNames;
            page->addData(dto);
        }
    }

    return page;
}
