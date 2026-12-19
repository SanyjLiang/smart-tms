package com.zeroone.star.j7.maintain.service;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.maintain.InsuranceAddDTO;
import com.zeroone.star.project.dto.j7.maintain.InsuranceBatchDeleteDTO;
import com.zeroone.star.project.dto.j7.maintain.InsuranceModifyDTO;
import com.zeroone.star.project.query.j7.maintain.InsuranceQuery;
import com.zeroone.star.project.vo.j7.maintain.InsuranceVO;
import jakarta.servlet.http.HttpServletResponse;

/**
 * <p>
 * 保险管理服务接口
 * </p>
 *
 * @author yuji
 * @version 1.0.0
 */
public interface IInsuranceService {

    PageDTO<InsuranceVO> queryInsurancePage(InsuranceQuery query);

    void addInsurance(InsuranceAddDTO dto);

    void modifyInsurance(InsuranceModifyDTO dto);

    void removeInsurance(InsuranceBatchDeleteDTO dto);

    void exportInsurance(InsuranceQuery query, HttpServletResponse response);
}
