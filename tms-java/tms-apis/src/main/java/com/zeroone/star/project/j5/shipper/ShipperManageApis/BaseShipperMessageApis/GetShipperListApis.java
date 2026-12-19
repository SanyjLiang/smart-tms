package com.zeroone.star.project.j5.shipper.ShipperManageApis.BaseShipperMessageApis;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j5.shipper.zzh.ShipperListQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.shipper.zzh.ShipperListVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.GetMapping;

public interface GetShipperListApis {
    /**
     * 获取货主列表（条件+分页）
     * @param condition 列表查询条件（含分页参数）
     * @return 货主分页数据
     */
    @Operation(summary = "获取货主列表", description = "按关键字与表头筛选条件分页查询货主，返回列表全部展示列")
    @ApiResponse(responseCode = "200", description = "查询成功")
    @GetMapping("Shipper/Manage/GetShipperList")
    JsonVO<PageDTO<ShipperListVO>> queryShipperList(
            @Parameter(description = "货主列表查询条件（含分页）") @Valid ShipperListQuery condition);

}
