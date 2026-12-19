package com.zeroone.star.j8.transitcost.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.core.metadata.IPage;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.j8.transitcost.entity.TCarCostBasicInfo;
import com.zeroone.star.project.query.j8.transitcost.CostDailyQuery;
import com.zeroone.star.project.vo.j8.transitcost.CostDailyDetailExportVO;
import com.zeroone.star.project.vo.j8.transitcost.CostDailyVO;
import org.apache.ibatis.annotations.Param;

import java.math.BigDecimal;
import java.util.List;

/**
 * <p>
 * 描述：费用日报 Mapper 接口
 * 基础 CRUD 继承 BaseMapper（操作 t_car_cost_basic_info），
 * 联查统计复用 domain 模块的 CostDailyVO / CostDailyDetailExportVO 作为结果模型。
 * </p>
 * 版权：&copy;01星球
 * 地址：01星球总部
 *
 * @author ying
 * @version 1.0.0
 */
public interface CostDailyMapper extends BaseMapper<TCarCostBasicInfo> {

    /**
     * 条件 + 分页查询费用日报（汇总）
     *
     * @param page  分页对象
     * @param query 查询条件
     * @return 分页结果
     */
    IPage<CostDailyVO> queryPage(Page<?> page, @Param("query") CostDailyQuery query);

    /**
     * 按条件查询导出明细（不分页），结果直接映射 domain 模块的 CostDailyDetailExportVO
     *
     * @param query 查询条件
     * @return 导出明细列表
     */
    List<CostDailyDetailExportVO> queryList(@Param("query") CostDailyQuery query);

    /**
     * 修改运单应收运费：只在「未提交核算」且同企业时生效
     *
     * @param waybillId     运单ID
     * @param enterpriseId  当前企业ID
     * @param receiveAmount 新运费
     * @return 影响行数（0 表示运单不存在或已提交核算）
     */
    int updateFreight(@Param("waybillId") Long waybillId,
                      @Param("enterpriseId") Long enterpriseId,
                      @Param("receiveAmount") BigDecimal receiveAmount);
}
