package com.zeroone.star.statistics.mapper;

import com.zeroone.star.project.dto.j10.sale.SalesReceiveFilterDTO;
import com.zeroone.star.project.vo.j10.sale.SalesReceiveVO;
import com.zeroone.star.project.vo.j10.sale.SalesTargetVO;
import com.zeroone.star.statistics.entity.EmployeeSalesTargetDO;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;
import java.math.BigDecimal;
import java.time.LocalDateTime;
import java.util.List;

@Mapper
public interface SalesStatisticsMapper {
    String selectSalesRoleCode();
    long countSalesEmployees(@Param("enterpriseId") Long enterpriseId, @Param("employeeId") Long employeeId, @Param("roleCode") String roleCode);
    List<SalesTargetVO> selectSalesEmployees(@Param("enterpriseId") Long enterpriseId, @Param("employeeId") Long employeeId, @Param("roleCode") String roleCode, @Param("offset") long offset, @Param("size") long size);
    List<EmployeeSalesTargetDO> selectTargets(@Param("enterpriseId") Long enterpriseId, @Param("year") Integer year, @Param("employeeIds") List<Long> employeeIds);
    long countReceivables(@Param("enterpriseId") Long enterpriseId, @Param("filter") SalesReceiveFilterDTO filter, @Param("start") LocalDateTime start, @Param("end") LocalDateTime end);
    BigDecimal sumReceivables(@Param("enterpriseId") Long enterpriseId, @Param("filter") SalesReceiveFilterDTO filter, @Param("start") LocalDateTime start, @Param("end") LocalDateTime end);
    List<SalesReceiveVO> selectReceivables(@Param("enterpriseId") Long enterpriseId, @Param("filter") SalesReceiveFilterDTO filter, @Param("start") LocalDateTime start, @Param("end") LocalDateTime end, @Param("offset") Long offset, @Param("size") Long size);
}
