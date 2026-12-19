package com.zeroone.star.project.j5.shipper.ShipperManageApis.BaseShipperMessageApis;

import com.zeroone.star.project.query.j5.shipper.zzh.ShipperNameQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.shipper.zzh.ShipperNameVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.GetMapping;

import java.util.List;

public interface GetShipperNameApis {
    /**
     * 获取货主名称列表
     * @param condition 货主名称查询条件
     * @return 货主名称列表
     */
    @Operation(summary = "获取货主名称列表", description = "按关键字模糊匹配货主名称/货主简称/创建人，不分页，按 limit 限量")
    @ApiResponse(responseCode = "200", description = "查询成功")
    @GetMapping("Shipper/Manage/GetShipperNames")
    JsonVO<List<ShipperNameVO>> queryShipperNames(
            @Parameter(description = "货主名称查询条件") @Valid ShipperNameQuery condition);
}
