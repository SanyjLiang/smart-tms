package com.zeroone.star.j8.receivable.service;

import com.zeroone.star.j8.receivable.entity.RocOrderRow;
import com.zeroone.star.project.vo.j8.receivable.RocOrderVO;
import com.zeroone.star.project.vo.j8.receivable.RocShowVO;
import org.mapstruct.Mapper;
import org.mapstruct.ReportingPolicy;

import java.time.LocalDateTime;
import java.time.ZoneId;
import java.util.Date;

@Mapper(componentModel = "spring", unmappedTargetPolicy = ReportingPolicy.IGNORE)
public interface RocConverter {
    ZoneId BUSINESS_ZONE = ZoneId.of("Asia/Shanghai");

    RocShowVO toSummary(RocOrderRow row);

    RocOrderVO toDetail(RocOrderRow row);

    default Date toDate(LocalDateTime value) {
        return value == null ? null : Date.from(value.atZone(BUSINESS_ZONE).toInstant());
    }

    default Byte toByte(Boolean value) {
        return value == null ? null : (byte) (value ? 1 : 0);
    }

    default Integer toInteger(Boolean value) {
        return value == null ? null : value ? 1 : 0;
    }
}
