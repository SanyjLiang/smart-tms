package com.zeroone.star.j8.receivable.service;

import com.zeroone.star.j8.receivable.entity.TReceiveOrderVerification;
import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.dto.j8.receivable.BatchVerificationDTO;
import com.zeroone.star.project.dto.j8.receivable.VerificationDTO;
import com.zeroone.star.project.dto.j8.receivable.VerificationVoidDTO;
import com.zeroone.star.project.j8.receivable.VerificationApis;
import com.zeroone.star.project.query.j8.receivable.ReceiveOrderQuery;
import com.zeroone.star.project.vo.JsonVO;
import io.swagger.v3.oas.annotations.Parameter;
import jakarta.servlet.http.HttpServletResponse;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.RequestBody;

/**
 * <p>
 * 收款单-核销记录 服务类
 * </p>
 *
 * @author saber
 * @since 2026-11-24
 */
public interface ITReceiveOrderVerificationService extends IService<TReceiveOrderVerification>
{

    void confirm(VerificationDTO dto);

    void batchConfirm(VerificationDTO dto);

    void voidVerification(VerificationVoidDTO dto);

    void export(ReceiveOrderQuery query,HttpServletResponse response);




}
