package com.zeroone.star.statistics.service.impl;

import com.zeroone.star.project.vo.j10.sale.SalesTargetMonthVO;
import com.zeroone.star.project.vo.j10.sale.SalesReceiveVO;
import com.zeroone.star.statistics.entity.EmployeeSalesTargetDO;
import com.zeroone.star.statistics.result.SalesReceiveExportRow;
import org.mapstruct.Mapper;
import java.util.List;

@Mapper(componentModel = "spring")
public interface SalesStatisticsConvertMapper {
    List<SalesTargetMonthVO> toMonths(List<EmployeeSalesTargetDO> targets);
    List<SalesReceiveExportRow> toExportRows(List<SalesReceiveVO> rows);
}
