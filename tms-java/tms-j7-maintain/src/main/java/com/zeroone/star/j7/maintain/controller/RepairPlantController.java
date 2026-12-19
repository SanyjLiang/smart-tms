package com.zeroone.star.j7.maintain.controller;

import com.zeroone.star.j7.maintain.service.IRepairPlantService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.maintain.QueryRepairPlantDTO;
import com.zeroone.star.project.dto.j7.maintain.repairPlantDTO;
import com.zeroone.star.project.j7.maintain.RepairPlantApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j7.maintain.repairPlantVO;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import lombok.extern.slf4j.Slf4j;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 描述：维修地点控制器（接口设计阶段空实现，后续业务开发补充实现）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j7组
 * @version 1.0.0
 */
@Slf4j
@Tag(name = "维修地点")
@RestController
@RequestMapping("/repair-plant")
public class RepairPlantController implements RepairPlantApis {
    @Resource
    private IRepairPlantService repairPlantService;
    @Override
    @PostMapping("/page/query")
    public JsonVO<PageDTO<repairPlantVO>> queryRepairPlantList(@RequestBody QueryRepairPlantDTO query) {
        return JsonVO.success(repairPlantService.listReview(query));
    }

    @Override
    @PostMapping("/add")
    public JsonVO<Long> addRepairPlant(@RequestBody repairPlantDTO repairPlantDTO) {
        return JsonVO.success(repairPlantService.addRepairPlant(repairPlantDTO));
    }

    @Override
    @PostMapping("/modify")
    public JsonVO<Long> modifyRepairPlant(@RequestBody repairPlantDTO repairPlantDTO) {
        // 接口设计阶段，暂不实现业务逻辑
        return JsonVO.success(repairPlantService.modifyRepairPlant(repairPlantDTO));
    }

    @Override
    @GetMapping("/delete/{id}")
    public JsonVO<Long> deleteRepairPlant(@PathVariable Long id) {
        // 接口设计阶段，暂不实现业务逻辑
        return JsonVO.success(repairPlantService.deleteRepairPlant(id));
    }
}
