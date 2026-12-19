package com.zeroone.star.statistics.mapper;

import com.zeroone.star.project.dto.j10.statistics.WaybillReportDTO;
import com.zeroone.star.project.dto.j10.statistics.WaybillCostDTO;
import com.zeroone.star.project.query.j10.statistics.WaybillProfitQuery;
import com.zeroone.star.project.vo.j10.statistics.WaybillProfitVO;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;
import java.util.List;

/** 运单利润数据访问：先查运单主数据，再按运单 ID 批量查关联资料、合同和费用明细。@author RecursiveEcho */
@Mapper
public interface WaybillProfitMapper {
    List<WaybillReportDTO> query(@Param("enterpriseId") long enterpriseId,
                                @Param("q") WaybillProfitQuery query);

    List<WaybillProfitVO> selectRelatedInfo(@Param("enterpriseId") long enterpriseId,
                                          @Param("waybillIdList") List<Long> waybillIdList);

    List<WaybillProfitVO> selectContracts(@Param("enterpriseId") long enterpriseId,
                                        @Param("waybillIdList") List<Long> waybillIdList);

    List<WaybillCostDTO> selectPayCosts(@Param("enterpriseId") long enterpriseId,
                                      @Param("waybillIdList") List<Long> waybillIdList);

    List<WaybillCostDTO> selectReceiveCosts(@Param("enterpriseId") long enterpriseId,
                                          @Param("waybillIdList") List<Long> waybillIdList);
}
