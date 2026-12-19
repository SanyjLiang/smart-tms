package com.zeroone.star.statistics.mapper;

import com.zeroone.star.project.dto.j10.sale.EmployeeDTO;
import com.zeroone.star.project.dto.j10.sale.DepartmentManagerDTO;
import com.zeroone.star.project.dto.j10.statistics.EmployeeScheduleOrderDTO;
import com.zeroone.star.project.dto.j10.statistics.EmployeeScheduleWaybillDTO;
import com.zeroone.star.project.dto.j10.statistics.WaybillCostDTO;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;
import java.time.LocalDate;
import java.util.List;

/** 运营日报数据访问：分步批量查询员工、异常订单、运单、费用和部门负责人。@author RecursiveEcho */
@Mapper
public interface ScheduleDayStatisticMapper {
    List<EmployeeDTO> queryEmployeeList(@Param("enterpriseId") long enterpriseId,
                                       @Param("departmentId") Long departmentId);

    List<EmployeeScheduleOrderDTO> selectOrderBySchedule(@Param("enterpriseId") long enterpriseId,
            @Param("employeeIdList") List<Long> employeeIdList,
            @Param("startDate") LocalDate startDate, @Param("endDate") LocalDate endDate);

    List<EmployeeScheduleWaybillDTO> selectWaybillBySchedule(@Param("enterpriseId") long enterpriseId,
            @Param("employeeIdList") List<Long> employeeIdList,
            @Param("startDate") LocalDate startDate, @Param("endDate") LocalDate endDate);

    List<WaybillCostDTO> selectCostByWaybillIdList(@Param("enterpriseId") long enterpriseId,
                                                @Param("waybillIdList") List<Long> waybillIdList);

    List<DepartmentManagerDTO> selectDepartmentManagers(@Param("enterpriseId") long enterpriseId,
                                                      @Param("departmentIdList") List<Long> departmentIdList);
}
