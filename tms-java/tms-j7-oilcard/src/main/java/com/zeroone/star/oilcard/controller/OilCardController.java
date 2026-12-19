package com.zeroone.star.oilcard.controller;

import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.fasterxml.jackson.databind.ObjectMapper;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.oil.oilm.OilCardDistributeDTO;
import com.zeroone.star.oilcard.entity.OilCardBalanceRecordDO;
import com.zeroone.star.project.j7.oil.oilm.OilCardApis;
import com.zeroone.star.oilcard.service.impl.OilCardService;
import com.zeroone.star.project.vo.JsonVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.format.annotation.DateTimeFormat;
import org.springframework.http.HttpStatus;
import org.springframework.http.MediaType;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RequestParam;
import org.springframework.web.bind.annotation.RestController;

import java.math.BigDecimal;
import java.time.LocalDateTime;
import java.util.Map;

/**
 * <p>
 * 描述：油卡交易操作控制器：圈回、挂失圈回、分配副卡、交易记录查询
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Drums小白
 * @version 1.0.0
 */
@RestController
@RequestMapping("/oil-card")
@Tag(name = "油卡交易操作")
public class OilCardController implements OilCardApis {

    @Resource
    private OilCardService oilCardService;

    @Resource
    private ObjectMapper objectMapper;

    @Override
    @PostMapping("/recall")
    @Operation(summary = "圈回：将副卡指定金额转回关联主卡")
    public ResponseEntity<String> recall(
            @RequestParam("oilCardId") Long oilCardId,
            @RequestParam("amount") BigDecimal amount,
            @RequestParam(value = "remark", required = false) String remark) {
        OilCardDistributeDTO dto = new OilCardDistributeDTO();
        dto.setOilCardId(oilCardId);
        dto.setChangeAmount(amount);
        dto.setRemark(remark);
        oilCardService.recallFromSlaveCard(dto, false);
        return ok(JsonVO.success("圈回成功"));
    }

    @Override
    @PostMapping("/lost-recall")
    @Operation(summary = "挂失圈回：全额圈回副卡余额并禁用副卡")
    public ResponseEntity<String> lostRecall(
            @RequestParam("oilCardId") Long oilCardId,
            @RequestParam(value = "remark", required = false) String remark) {
        OilCardDistributeDTO dto = new OilCardDistributeDTO();
        dto.setOilCardId(oilCardId);
        dto.setRemark(remark);
        oilCardService.recallFromSlaveCard(dto, true);
        return ok(JsonVO.success("挂失圈回成功"));
    }

    @Override
    @PostMapping("/distribute")
    @Operation(summary = "分配副卡：从关联主卡分配金额到副卡")
    public ResponseEntity<String> distribute(
            @RequestParam("oilCardId") Long oilCardId,
            @RequestParam("amount") BigDecimal amount,
            @RequestParam(value = "remark", required = false) String remark) {
        OilCardDistributeDTO dto = new OilCardDistributeDTO();
        dto.setOilCardId(oilCardId);
        dto.setChangeAmount(amount);
        dto.setRemark(remark);
        oilCardService.updateBalanceBySlavaCardDistribution(dto);
        return ok(JsonVO.success("分配成功"));
    }

    @Override
    @GetMapping("/query-records")
    @Operation(summary = "获取油卡交易记录（条件+分页）")
    public ResponseEntity<String> queryRecords(
            @RequestParam("oilCardId") Long oilCardId,
            @RequestParam(value = "recordType", required = false) Integer recordType,
            @RequestParam(value = "startTime", required = false)
            @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss") LocalDateTime startTime,
            @RequestParam(value = "endTime", required = false)
            @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss") LocalDateTime endTime,
            @RequestParam(value = "pageIndex", defaultValue = "1") Long pageIndex,
            @RequestParam(value = "pageSize", defaultValue = "10") Long pageSize) {
        Page<OilCardBalanceRecordDO> page = oilCardService.queryRecords(oilCardId, recordType,
                startTime, endTime, pageIndex, pageSize);
        return ok(JsonVO.success(PageDTO.create(page)));
    }

    private ResponseEntity<String> ok(Object body) {
        try {
            return ResponseEntity.ok()
                    .contentType(MediaType.APPLICATION_JSON)
                    .body(objectMapper.writeValueAsString(body));
        } catch (Exception e) {
            return ResponseEntity.status(HttpStatus.INTERNAL_SERVER_ERROR)
                    .contentType(MediaType.APPLICATION_JSON)
                    .body("{\"code\":9994,\"message\":\"响应序列化失败\",\"data\":null}");
        }
    }
}
