package com.zeroone.star.j8.transitcost.service;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.transitcost.CostDailyConfirmDTO;
import com.zeroone.star.project.dto.j8.transitcost.UpdateFreightDTO;
import com.zeroone.star.project.query.j8.transitcost.CostDailyQuery;
import com.zeroone.star.project.vo.j8.transitcost.CostDailyDetailExportVO;
import com.zeroone.star.project.vo.j8.transitcost.CostDailyVO;

import java.util.List;

/**
 * <p>
 * 描述：费用日报 服务接口
 * 复用 domain 模块的 DTO / Query / VO，不新增领域模型。
 * </p>
 * 版权：&copy;01星球
 * 地址：01星球总部
 *
 * @author ying
 * @version 1.0.0
 */
public interface CostDailyService {

    /**
     * 条件 + 分页查询费用日报（汇总）
     *
     * @param query 查询条件
     * @return 分页结果
     */
    PageDTO<CostDailyVO> queryPage(CostDailyQuery query);

    /**
     * 批量确认/反确认
     *
     * @param dto 确认入参（ID列表 + 目标状态）
     * @return 是否成功
     */
    boolean confirm(CostDailyConfirmDTO dto);

    /**
     * 按条件查询导出明细（导出格式 = domain 的 CostDailyDetailExportVO）
     *
     * @param query 查询条件
     * @return 导出明细列表
     */
    List<CostDailyDetailExportVO> queryForExport(CostDailyQuery query);

    /**
     * 编辑运费：修改运单应收运费；已提交核算的运单不允许修改
     *
     * @param dto 运单ID + 新运费
     */
    void updateFreight(UpdateFreightDTO dto);
}
