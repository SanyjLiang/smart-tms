package com.zeroone.star.j7.maintain.controller;
import com.zeroone.star.j7.maintain.service.MaintenanceService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.maintain.MaintenanceAddDTO;
import com.zeroone.star.project.dto.j7.maintain.MaintenanceDTO;
import com.zeroone.star.project.j7.maintain.MaintenanceApis;
import com.zeroone.star.project.query.j7.maintain.MaintenanceQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j7.maintain.MaintenanceVO;
import jakarta.validation.Valid;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.web.bind.annotation.*;

/**
 * <p>
 * 描述：车辆保养控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 庸人の自扰
 * @version 1.0.0
 */
@RestController
@RequestMapping("/maintenance")
public class MaintenanceController implements MaintenanceApis {
    @Autowired
    private MaintenanceService maintenanceService;

    @Override
    @PostMapping("/page/query")
    public JsonVO<PageDTO<MaintenanceVO>> queryMaintenanceList(@RequestBody @Valid MaintenanceQuery query) {
        return JsonVO.success(maintenanceService.listMaintenance(query));
    }

    @Override
    @PostMapping("/add")
    public JsonVO<Long> addMaintenance(@RequestBody @Valid MaintenanceAddDTO addDTO) {
        return JsonVO.success(maintenanceService.addMaintenance(addDTO));
    }

    @Override
    @PostMapping("/update")
    public JsonVO<Long> modifyMaintenance(@RequestBody @Valid MaintenanceDTO maintenanceDTO) {
        return JsonVO.success(maintenanceService.modifyMaintenance(maintenanceDTO));
    }

    @Override
    @DeleteMapping("/delete")
    public JsonVO<Long> removeMaintenance(Long maintenanceId) {
        return JsonVO.success(maintenanceService.removeMaintenance(maintenanceId));
    }


}
