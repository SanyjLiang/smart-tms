package com.zeroone.star.tmsShipper.controller.TraceReviewControllers;




import com.zeroone.star.project.dto.j5.shipper.clrdja.FollowAddDTO;


import com.zeroone.star.project.j5.shipper.ShipperManageApis.TraceReviewApis.FollowAddApis_clrdja;
import com.zeroone.star.project.vo.JsonVO;

import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import jakarta.validation.Valid;


import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

@RestController
@Tag(name = "跟进记录")
@RequestMapping("/follow")
public class FollowAddController_clrdja implements FollowAddApis_clrdja {

    @PostMapping("/add")
    @Operation(summary = "新增跟进记录")
    @Override
    public JsonVO<Long> addFollow(@Valid @RequestBody FollowAddDTO dto) {
        return JsonVO.success(null);
    }
}
