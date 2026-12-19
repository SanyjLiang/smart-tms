package com.zeroone.star.oilcard.controller;

import com.zeroone.star.oilcard.service.impl.OilCardService;
import com.zeroone.star.project.vo.JsonVO;
import lombok.extern.slf4j.Slf4j;
import org.springframework.http.HttpStatus;
import org.springframework.http.MediaType;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.ExceptionHandler;
import org.springframework.web.bind.annotation.RestControllerAdvice;

/**
 * <p>
 * 描述：油卡模块油卡模块异常处理，业务校验异常统一转为 JsonVO 提示
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Drums小白
 * @version 1.0.0
 */
@Slf4j
@RestControllerAdvice
public class OilCardExceptionHandler {

    /**
     * 业务校验异常（参数/状态/余额校验失败等），返回 400 与具体原因
     */
    @ExceptionHandler({IllegalArgumentException.class, OilCardService.RechargeException.class})
    public ResponseEntity<JsonVO<Void>> handleBadRequest(RuntimeException e) {
        log.info("油卡业务校验未通过：{}", e.getMessage());
        return ResponseEntity.status(HttpStatus.BAD_REQUEST)
                .contentType(MediaType.APPLICATION_JSON)
                .body(JsonVO.create(null, HttpStatus.BAD_REQUEST.value(), e.getMessage()));
    }
}
