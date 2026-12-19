package com.zeroone.star.statistics.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.core.metadata.IPage;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.query.j10.customer.CustomerProfitFilterQuery;
import com.zeroone.star.statistics.entity.CustomerGrossProfitDetailsDO;
import com.zeroone.star.statistics.entity.Waybill;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;

import java.util.List;

/**
 * <p>
 * 描述：客户毛利统计 Mapper
 * </p>
 *
 * @author j10组-Eye
 * @version 1.0.2
 */
@Mapper
public interface CustomerGrossProfitMapper extends BaseMapper<Waybill> {

    /**
     * 按货主聚合查询客户毛利（不分页，用于导出和汇总）
     *
     * @param query 筛选条件，excludeStatus 由 Service 赋值
     */
    List<CustomerGrossProfitDetailsDO> selectProfitList(@Param("query") CustomerProfitFilterQuery query);

    /**
     * 按货主聚合查询客户毛利（分页）
     *
     * @param page  分页参数，由 MyBatis-Plus 分页插件接管
     * @param query 筛选条件
     */
    IPage<CustomerGrossProfitDetailsDO> selectProfitPage(Page<CustomerGrossProfitDetailsDO> page,
                                                         @Param("query") CustomerProfitFilterQuery query);
}
