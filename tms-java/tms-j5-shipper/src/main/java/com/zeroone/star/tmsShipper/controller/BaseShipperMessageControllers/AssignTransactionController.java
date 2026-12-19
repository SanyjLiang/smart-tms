package com.zeroone.star.tmsShipper.controller.BaseShipperMessageControllers;
import com.zeroone.star.project.dto.j5.shipper.ggk.AssignTransactionDTO;
import com.zeroone.star.project.j5.shipper.ShipperManageApis.BaseShipperMessageApis.AssignTransactionApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.tmsShipper.mapper.ggkmapper.AssignTrasactionMapper;
import com.zeroone.star.tmsShipper.service.BaseShipperMessageServices.AssignTransactionService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.boot.autoconfigure.data.redis.RedisProperties;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RestController;
import java.util.List;
@RestController
@Tag(name="货主基础信息")
public class AssignTransactionController implements AssignTransactionApis {
    @Resource
    AssignTrasactionMapper mapper;
    @Resource
    AssignTransactionService service;
    @PutMapping("/assigntransaction")
    @Operation(summary = "分配业务负责人")
    @Override
    public List<JsonVO<String>> assignTransaction(@RequestBody List<AssignTransactionDTO> assignTransactionDTOs) {
        return service.assignTransaction(assignTransactionDTOs);
    }
}
