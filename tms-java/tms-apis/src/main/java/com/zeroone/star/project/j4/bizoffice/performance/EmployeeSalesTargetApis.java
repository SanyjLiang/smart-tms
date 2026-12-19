package com.zeroone.star.project.j4.bizoffice.performance;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.performance.EmployeeSalesTargetAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.performance.EmployeeSalesTargetModifyDTO;
import com.zeroone.star.project.query.j4.bizoffice.performance.EmployeeSalesTargetQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j4.bizoffice.performance.EmployeeSalesTargetVO;

/**
 * <p>
 * 描述：员工业绩目标管理接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 友人帐
 * @version 1.0.0
 */
public interface EmployeeSalesTargetApis {

    /**
     * 新建业绩目标
     * <p>为指定员工新建某年某月的业绩目标：员工ID + 年月唯一，重复设置请走修改接口；
     * 返回新增业绩目标的主键ID</p>
     * @param dto 业绩目标新增数据
     * @return 新增业绩目标的主键ID
     */
    JsonVO<Long> addEmployeeSalesTarget(EmployeeSalesTargetAddDTO dto);

    /**
     * 修改业绩目标
     * <p>按业绩目标ID修改员工、年月、目标金额与备注；返回被修改的业绩目标主键ID</p>
     * @param dto 业绩目标修改数据
     * @return 修改的业绩目标主键ID
     */
    JsonVO<Long> modifyEmployeeSalesTarget(EmployeeSalesTargetModifyDTO dto);

    /**
     * 删除业绩目标
     * <p>按业绩目标ID删除业绩目标，返回被删除的主键ID</p>
     * @param targetId 待删除的业绩目标ID
     * @return 删除的业绩目标主键ID
     */
    JsonVO<Long> removeEmployeeSalesTarget(Long targetId);

    /**
     * 获取业绩目标列表（条件+分页）
     * <p>按员工姓名关键字（模糊匹配）、年份、月份分页查询，返回员工、年月、目标金额与创建/更新时间</p>
     * @param query 员工姓名关键词、年份、月份及分页参数
     * @return 分页后的业绩目标列表
     */
    JsonVO<PageDTO<EmployeeSalesTargetVO>> queryEmployeeSalesTargetPage(EmployeeSalesTargetQuery query);

    /**
     * 获取业绩目标详情
     * <p>按业绩目标ID查询，返回员工信息、年月、目标金额与备注</p>
     * @param targetId 业绩目标ID
     * @return 业绩目标详情
     */
    JsonVO<EmployeeSalesTargetVO> queryEmployeeSalesTargetDetail(Long targetId);
}
