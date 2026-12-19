package com.zeroone.star.tmsap.controller.OilApplyControllers;
import com.zeroone.star.project.dto.j5.shipper.ggk.oilcardoutDTO;
import com.zeroone.star.project.j5.ap.OilApplyApis.OilCardOutApi;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.tmsap.service.OilApplyServices.OilCardOutService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RestController;
@RestController
@Tag(name="应付油卡")
@Service
public class oilcardoutController implements OilCardOutApi {
    @Resource
    OilCardOutService oilCardOutService;
    @PutMapping("/oilcardout")
    @Operation(summary = "油卡作废")
    @Override
    public JsonVO<String> oilcardoutapi(oilcardoutDTO oilcard) {
        return oilCardOutService.oilcardoutapi(oilcard);
    }
}
