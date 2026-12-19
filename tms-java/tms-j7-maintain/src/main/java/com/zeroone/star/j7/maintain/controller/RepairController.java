package com.zeroone.star.j7.maintain.controller;

import com.zeroone.star.j7.maintain.service.IRepairService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.maintain.RepairAddDTO;
import com.zeroone.star.project.dto.j7.maintain.RepairDTO;
import com.zeroone.star.project.j7.maintain.RepairApis;
import com.zeroone.star.project.query.j7.maintain.RepairQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j7.maintain.RepairVO;
import jakarta.annotation.Resource;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 描述：维修管理控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 啵挨白
 * @version 1.0.0
 */
@RestController
@RequestMapping("/repair")
public class RepairController implements RepairApis {

    @Resource
    private IRepairService repairService;

    @Override
    @PostMapping("/page/query")
    public JsonVO<PageDTO<RepairVO>> queryRepairList(@RequestBody @Valid RepairQuery query) {
        return JsonVO.success(repairService.listRepair(query));
    }

    @Override
    @PostMapping("/add")
    public JsonVO<Long> addRepair(@RequestBody @Valid RepairAddDTO addDTO) {
        return JsonVO.success(repairService.addRepair(addDTO));
    }

    @Override
    @PostMapping("/update")
    public JsonVO<Long> modifyRepair(@RequestBody @Valid RepairDTO repairDTO) {
        return JsonVO.success(repairService.modifyRepair(repairDTO));
    }

    @Override
    @GetMapping("/delete/{repairId}")
    public JsonVO<Long> removeRepair(@PathVariable("repairId") Long repairId) {
        return JsonVO.success(repairService.removeRepair(repairId));
    }
}
