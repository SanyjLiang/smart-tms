package com.zeroone.star.j7.maintain.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.j7.maintain.entity.Insurance;
import com.zeroone.star.project.query.j7.maintain.InsuranceQuery;
import com.zeroone.star.project.vo.j7.maintain.InsuranceVO;
import org.apache.ibatis.annotations.Param;

import java.util.List;

/**
 * <p>
 * 保险 Mapper 接口
 * </p>
 *
 * @author yuji
 * @version 1.0.0
 */
public interface InsuranceMapper extends BaseMapper<Insurance> {

    /**
     * 分页查询保险列表，并带出对象名称和保险公司名称。
     *
     * @param page  分页参数
     * @param query 查询条件
     * @return 保险分页数据
     */
    Page<InsuranceVO> selectInsurancePage(@Param("page") Page<InsuranceVO> page,
                                          @Param("query") InsuranceQuery query);

    /**
     * 查询不分页的保险列表，用于 Excel 导出。
     *
     * @param query 查询条件
     * @return 保险列表
     */
    List<InsuranceVO> selectInsuranceList(@Param("query") InsuranceQuery query);

    /**
     * 查询车辆所属企业，同时排除已删除车辆。
     *
     * @param vehicleId 车辆ID
     * @return 企业ID，不存在时返回 null
     */
    Long selectVehicleEnterpriseId(@Param("vehicleId") Long vehicleId);

    /**
     * 查询挂车所属企业，同时排除已删除挂车。
     *
     * @param bracketId 挂车ID
     * @return 企业ID，不存在时返回 null
     */
    Long selectBracketEnterpriseId(@Param("bracketId") Long bracketId);

    /**
     * 统计有效保险公司代码。
     *
     * @param companyCode 保险公司代码
     * @return 匹配数量
     */
    int countActiveInsuranceCompany(@Param("companyCode") String companyCode);

    /**
     * 统计未删除的重复保单号。
     *
     * @param policyNumber      保单号
     * @param excludeInsuranceId 修改时排除当前记录
     * @return 匹配数量
     */
    int countActivePolicyNumber(@Param("policyNumber") String policyNumber,
                                @Param("excludeInsuranceId") Long excludeInsuranceId);
}
