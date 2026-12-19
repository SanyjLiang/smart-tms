package com.zeroone.star.j8.receivable.controller;

import com.zeroone.star.j8.receivable.exception.ReceivableException;
import com.zeroone.star.j8.receivable.service.ITReceiveOrderService;
import com.zeroone.star.j8.receivable.service.ITReceiveOrderVerificationService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.receivable.VerificationDTO;
import com.zeroone.star.project.dto.j8.receivable.VerificationVoidDTO;
import com.zeroone.star.project.j8.receivable.VerificationApis;
import com.zeroone.star.project.query.j8.receivable.ReceiveOrderQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j8.receivable.TotalVerificationVO;
import com.zeroone.star.project.vo.j8.receivable.VerificationVO;
import jakarta.annotation.Resource;
import jakarta.servlet.http.HttpServletResponse;
import lombok.extern.slf4j.Slf4j;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 描述：应收核销 控制器
 * </p>
 * <p>列表/统计由 ITReceiveOrderService 实现；确认/批量/作废/导出由 ITReceiveOrderVerificationService 实现</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author saber, wumeng
 * @version 1.0.0
 */
@Slf4j
@RestController
@RequestMapping("/verification")
public class VerificationController implements VerificationApis {

    @Resource
    private ITReceiveOrderService receiveOrderService;

    @Resource
    private ITReceiveOrderVerificationService itReceiveOrderVerificationService;

    @Override
    public JsonVO<PageDTO<VerificationVO>> queryPage(ReceiveOrderQuery query) {
        try {
            return JsonVO.success(receiveOrderService.queryPage(query));
        } catch (ReceivableException e) {
            return JsonVO.create(null, e.getStatus().getCode(), e.getMessage());
        } catch (Exception e) {
            log.error("查询应收核销列表失败，条件：{}", query, e);
            return JsonVO.fail("查询应收核销列表失败");
        }
    }

    @Override
    public JsonVO<TotalVerificationVO> stat(ReceiveOrderQuery query) {
        try {
            return JsonVO.success(receiveOrderService.stat(query));
        } catch (ReceivableException e) {
            return JsonVO.create(null, e.getStatus().getCode(), e.getMessage());
        } catch (Exception e) {
            log.error("查询应收核销金额统计失败，条件：{}", query, e);
            return JsonVO.fail("查询应收核销金额统计失败");
        }
    }

    @Override
    public JsonVO<Void> confirm(VerificationDTO dto)
    {
        itReceiveOrderVerificationService.confirm(dto);
        return JsonVO.success(null);
    }

    @Override
    public JsonVO<Void> batchConfirm(VerificationDTO dto)
    {
        itReceiveOrderVerificationService.batchConfirm(dto);
        return JsonVO.success(null);
    }

    @Override
    public void export(ReceiveOrderQuery query, HttpServletResponse response) {
        itReceiveOrderVerificationService.export(query,response);
    }

    @Override
    public JsonVO<Void> voidVerification(VerificationVoidDTO dto) {
        itReceiveOrderVerificationService.voidVerification(dto);
        return JsonVO.success(null);
    }
}
