package com.zeroone.star.statistics.service.impl;

import com.zeroone.star.project.vo.j10.operation.PayFlowVO;
import com.zeroone.star.project.vo.j10.operation.ReceiveFlowVO;
import com.zeroone.star.statistics.entity.PayFlowRow;
import com.zeroone.star.statistics.entity.ReceiveFlowRow;
import org.mapstruct.Mapper;
import org.mapstruct.Mapping;
import org.mapstruct.Named;
import org.mapstruct.ReportingPolicy;

import java.time.LocalDate;
import java.time.LocalDateTime;

@Mapper(componentModel = "spring", unmappedTargetPolicy = ReportingPolicy.ERROR)
public interface MsCapitalFlowConvertMapper {

    @Mapping(target = "verificationTime", qualifiedByName = "toLocalDate")
    @Mapping(target = "attachments", ignore = true)
    ReceiveFlowVO toReceiveFlowVO(ReceiveFlowRow row);

    @Mapping(target = "attachments", ignore = true)
    PayFlowVO toPayFlowVO(PayFlowRow row);

    @Named("toLocalDate")
    default LocalDate toLocalDate(LocalDateTime value) {
        return value == null ? null : value.toLocalDate();
    }
}
