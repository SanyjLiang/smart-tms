package com.zeroone.star.bizoffice.mapper.performance;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.core.metadata.IPage;
import com.zeroone.star.bizoffice.entity.performance.EmployeeSalesTargetDO;
import com.zeroone.star.project.query.j4.bizoffice.performance.EmployeeSalesTargetQuery;
import com.zeroone.star.project.vo.j4.bizoffice.performance.EmployeeSalesTargetVO;
import org.apache.ibatis.annotations.Param;

/**
 * <p>
 * 描述：员工业绩目标 Mapper 接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author xiaojun
 * @version 1.0.0
 */
public interface EmployeeSalesTargetMapper extends BaseMapper<EmployeeSalesTargetDO> {

    /**
     * 分页查询业绩目标列表（JOIN 员工、部门，返回展示字段）
     *
     * @param page         分页参数
     * @param query        查询条件（关键字、年份、月份）
     * @param enterpriseId 企业ID（多租户隔离，从登录上下文取）
     * @return 业绩目标分页结果
     */
    IPage<EmployeeSalesTargetVO> selectTargetPage(IPage<EmployeeSalesTargetVO> page,
                                                 @Param("query") EmployeeSalesTargetQuery query,
                                                 @Param("enterpriseId") Long enterpriseId);

    /**
     * 按业绩目标ID查询详情（JOIN 员工、部门）
     *
     * @param targetId     业绩目标ID
     * @param enterpriseId 企业ID（多租户隔离）
     * @return 业绩目标详情，不存在返回 null
     */
    EmployeeSalesTargetVO selectTargetDetail(@Param("targetId") Long targetId,
                                             @Param("enterpriseId") Long enterpriseId);
}