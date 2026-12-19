package com.zeroone.star.j8.transitcost.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.core.metadata.IPage;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.j8.transitcost.entity.TWaybill;
import com.zeroone.star.project.query.j8.transitcost.WaybillQuery;
import com.zeroone.star.project.vo.j8.transitcost.WaybillVO;
import org.apache.ibatis.annotations.Param;

/**
 * <p>
 * 运单 Mapper 接口
 * </p>
 *
 * @author ying, saber
 * @since 2026-11-25
 */
public interface TWaybillMapper extends BaseMapper<TWaybill> {

    /**
     * 提交核算页-运单列表查询（条件 + 分页 + 企业隔离）
     *
     * @param page         分页对象
     * @param query        查询条件
     * @param enterpriseId 当前登录企业ID
     * @return 分页结果
     */
    IPage<WaybillVO> selectWaybillPage(Page<WaybillVO> page,
                                       @Param("query") WaybillQuery query,
                                       @Param("enterpriseId") Long enterpriseId);
}
