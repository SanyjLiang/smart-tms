package com.zeroone.star.tmsap.controller.GetPayListControllers;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.j5.ap.GetPayListApis.getApPageListApi;
import com.zeroone.star.project.query.j5.ap.GetApPageListQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.ap.GetApPageListVO;
import com.zeroone.star.tmsap.service.GetPayListServices.getApPageListService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.RestController;

import java.util.List;

@RestController
@Tag(name = "公用接口")
public class getApPageListController implements getApPageListApi {
    @Resource
    private getApPageListService getApPageListService;
    @Override
    @GetMapping("/get-ap-page-list")
    @Operation(summary = "获取付款单列表(分页+条件)")
    public JsonVO<PageDTO<GetApPageListVO>> getApPageList(GetApPageListQuery query) {
        PageDTO<GetApPageListVO> data = getApPageListService.getApPageList(query);
        return JsonVO.success(data);
    }
}
