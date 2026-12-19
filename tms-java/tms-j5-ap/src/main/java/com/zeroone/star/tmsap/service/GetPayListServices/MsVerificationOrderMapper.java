
package com.zeroone.star.tmsap.service.GetPayListServices;

import com.zeroone.star.project.dto.j5.ap.straw.OrderVerificationDTO;
import com.zeroone.star.tmsap.entity.TPayOrder;
import org.mapstruct.Mapper;
import org.mapstruct.ReportingPolicy;

import java.time.LocalDateTime;
import java.time.ZoneId;
import java.util.Date;

@Mapper(componentModel = "spring", unmappedTargetPolicy = ReportingPolicy.IGNORE)
public interface MsVerificationOrderMapper {

    /**
     * OrderVerificationDTO转TPayOrder
     * @param orderVerificationDto 订单核销DTO
     * @return TPayOrder
     */
    TPayOrder orderVerificationDtoToTPayOrder(OrderVerificationDTO orderVerificationDto);

    /**
     * Date转LocalDateTime，固定东八区（与@JsonFormat的GMT+8保持一致），
     * 避免MapStruct默认按JVM时区转换导致容器（UTC）环境下偏移8小时
     */
    default LocalDateTime dateToLocalDateTime(Date date) {
        return date == null ? null
                : date.toInstant().atZone(ZoneId.of("Asia/Shanghai")).toLocalDateTime();
    }
}
