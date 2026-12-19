package com.zeroone.star.tmsShipper.controller.BaseShipperMessageControllers;
import com.zeroone.star.project.dto.j5.shipper.ggk.pdresultDTO;
import com.zeroone.star.project.j5.shipper.ShipperManageApis.BaseShipperMessageApis.PdResultApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.tmsShipper.service.BaseShipperMessageServices.PdresultService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RestController;
import java.util.List;
@RestController
@Tag(name="货主基础信息")
@Service
public class pdresultController implements PdResultApis {
    @Resource
    PdresultService pdresultService;
    @PutMapping("pdresult")
    @Operation(summary = "校验信息")
    @Override
    public List<JsonVO<String>> pdresultapis(@RequestBody List<pdresultDTO> pdresultDTOS) {
        return pdresultService.pdresultapis(pdresultDTOS);
    }

}
