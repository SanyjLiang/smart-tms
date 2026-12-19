package com.zeroone.star.j8.receivable.controller;

import com.zeroone.star.j8.receivable.service.IRocService;
import com.zeroone.star.j8.receivable.service.RocException;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.receivable.RocConfirmDto;
import com.zeroone.star.project.dto.j8.receivable.RocInvalidDto;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.j8.receivable.RocApis;
import com.zeroone.star.project.query.j8.receivable.RocExportQuery;
import com.zeroone.star.project.query.j8.receivable.RocQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j8.receivable.RocOrderVO;
import com.zeroone.star.project.vo.j8.receivable.RocShowVO;
import jakarta.servlet.http.HttpServletResponse;
import lombok.RequiredArgsConstructor;
import lombok.extern.slf4j.Slf4j;
import org.springframework.dao.DataAccessException;
import org.springframework.http.converter.HttpMessageNotReadableException;
import org.springframework.web.bind.annotation.ExceptionHandler;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 描述： 应收核算控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 影
 * @version 1.0.0
 */
@RestController
@RequestMapping("/receive-order")
@RequiredArgsConstructor
@Slf4j
public class RocController implements RocApis {
    private final IRocService rocService;

    @Override
    public JsonVO<PageDTO<RocShowVO>> queryRocShowList(RocQuery query) {
        return JsonVO.success(rocService.queryPage(query));
    }

    @Override
    public JsonVO<RocOrderVO> getRocOrder(RocQuery query) {
        return JsonVO.success(rocService.getDetail(query.getReceiveOrderId()));
    }

    @Override
    public JsonVO<Long> rocConfirm(RocConfirmDto rocConfirmDto) {
        return JsonVO.success(rocService.confirm(rocConfirmDto));
    }

    @Override
    public JsonVO<Long> rocInvalid(RocInvalidDto rocInvalidDto) {
        return JsonVO.success(rocService.voidOrder(rocInvalidDto));
    }

    @ExceptionHandler(RocException.class)
    public JsonVO<Void> handleBusinessException(RocException exception) {
        return JsonVO.create(null, exception.getStatus().getCode(), exception.getMessage());
    }

    @ExceptionHandler(HttpMessageNotReadableException.class)
    public JsonVO<Void> handleInvalidBody() {
        return JsonVO.create(null, ResultStatus.PARAMS_INVALID);
    }

    @ExceptionHandler(DataAccessException.class)
    public JsonVO<Void> handleDatabaseException(DataAccessException exception) {
        log.error("收款单操作数据库异常", exception);
        return JsonVO.create(null, ResultStatus.SERVER_ERROR);
    }

    @Override
    public void exportRocOrder(RocQuery query, HttpServletResponse response) {
        rocService.exportOrders(query, response);
    }

    @Override
    public void exportRocAccountInvoice(RocExportQuery query, HttpServletResponse response) {
        rocService.exportAccountInvoices(query, response);
    }

    @Override
    public void exportRocCheckDetailed(RocExportQuery query, HttpServletResponse response) {
        rocService.exportCheckDetails(query, response);
    }
}
