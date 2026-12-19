package com.zeroone.star.j8.transitcost.service;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.j8.transitcost.bo.SalaryBO;
import com.zeroone.star.j8.transitcost.entity.CarCostBasicInfoDO;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.transitcost.SalaryConfirmFlagDTO;
import com.zeroone.star.project.dto.j8.transitcost.SalaryDTO;
import com.zeroone.star.project.query.j8.transitcost.SalaryQuery;
import com.zeroone.star.project.vo.j8.transitcost.SalaryVO;

/**
 * <p>
 * 自有车-基本信息 服务类
 * </p>
 *
 * @author 七洛1037
 * @since 2026-11-23
 */
public interface ICarCostBasicInfoService extends IService<CarCostBasicInfoDO> {

    /**
     * 条件+分页查询工资列表（企业隔离）
     * @param query 查询条件
     * @param enterpriseId 当前登录企业id
     * @return 分页数据
     */
    PageDTO<SalaryVO> querySalaryPage(SalaryQuery query, Long enterpriseId);

    /**
     * 新增工资（校验链 + 服务端计算合计）
     * @param salaryBO 工资业务对象
     * @param enterpriseId 当前登录企业id
     * @return 新增记录主键
     */
    String addSalary(SalaryBO salaryBO, Long enterpriseId);

    /**
     * 修改工资（锁定运单 + 校验链 + 重算合计）
     * @param salaryBO 工资业务对象
     * @param enterpriseId 当前登录企业id
     */
    void modifySalary(SalaryBO salaryBO, Long enterpriseId);

    /**
     * 删除工资（按运单号定位；已确认的记录须先反确认）
     * @param salaryDTO 删除入参（waybillNumber 必填）
     * @param enterpriseId 当前登录企业id
     */
    void removeSalary(SalaryDTO salaryDTO, Long enterpriseId);

    /**
     * 批量确认 / 反确认（按运单号列表定位；要求每条运单都存在工资记录）
     * @param dto 确认状态 + 运单号列表
     * @param enterpriseId 当前登录企业id
     */
    void modifySalaryConfirmFlag(SalaryConfirmFlagDTO dto, Long enterpriseId);
}
