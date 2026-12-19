package com.zeroone.star.j8.transitcost.controller;

import com.alibaba.nacos.common.utils.CollectionUtils;
import com.zeroone.star.j8.transitcost.service.CostSubjectService;
import com.zeroone.star.j8.transitcost.utils.CostSubjectRedisKeyBuilder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.transitcost.CostSubjectAddDTO;
import com.zeroone.star.project.dto.j8.transitcost.CostSubjectDTO;
import com.zeroone.star.project.j8.transitcost.CostSubjectApis;
import com.zeroone.star.project.query.j8.transitcost.CostSubjectQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j8.transitcost.CostSubjectNameVO;
import com.zeroone.star.project.vo.j8.transitcost.CostSubjectVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import jakarta.servlet.http.HttpServletRequest;
import jakarta.validation.Valid;
import org.springframework.util.StringUtils;
import org.springframework.web.bind.annotation.*;

import java.util.List;
import java.util.concurrent.TimeUnit;

import org.springframework.data.redis.core.RedisTemplate;

/**
 * <p>
 * 描述：费用科目 控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Lx197, smartass
 * @version 1.0.0
 */
@RestController
@RequestMapping("/cost-subject")
@Tag(name = "费用科目")
public class CostSubjectController implements CostSubjectApis {

    @Resource
    private CostSubjectService costSubjectService;
    @Resource
    private RedisTemplate redisTemplate;
    @Resource
    private CostSubjectRedisKeyBuilder redisKeyBuilder;

    @Override
    public JsonVO<List<CostSubjectNameVO>> queryCostSubjectNameList() {
        String cacheKey = "costSubjectNameList:" + redisKeyBuilder.getVersion();
        List<CostSubjectNameVO> costSubjectNameList = (List<CostSubjectNameVO>) redisTemplate.opsForValue().get(cacheKey);
        //先查缓存，缓存没有则查数据库，并放入缓存
        if(CollectionUtils.isEmpty(costSubjectNameList)){
            costSubjectNameList = costSubjectService.listCostSubjectName();
            redisTemplate.opsForValue().set(cacheKey, costSubjectNameList, 5, TimeUnit.MINUTES);
            return JsonVO.success(costSubjectNameList);
        }
        return JsonVO.success(costSubjectNameList);
    }

    @Override
    @Operation(summary = "获取费用科目列表(条件+分页)")
    @GetMapping("costsubject")
    public JsonVO<PageDTO<CostSubjectVO>> queryCostSubjectList(CostSubjectQuery query) {
        String cacheKey = redisKeyBuilder.buildRedisKey(query);
        PageDTO<CostSubjectVO> costSubjectList = (PageDTO<CostSubjectVO>) redisTemplate.opsForValue().get(cacheKey);
        //先查缓存，缓存没有则查数据库，并放入缓存
        if(costSubjectList == null){
            costSubjectList = costSubjectService.listCostSubject(query);
            redisTemplate.opsForValue().set(cacheKey, costSubjectList, 5, TimeUnit.MINUTES);
            return JsonVO.success(costSubjectList);
        }
        return JsonVO.success(costSubjectList);
    }

    @Override
    @Operation(summary = "新增费用科目")
    @PostMapping("costsubject")
    public JsonVO<Long> addCostSubject(@RequestBody @Valid CostSubjectAddDTO dto) {
        Long newId = costSubjectService.saveCostSubject(dto);
        if (newId != null) {
            redisKeyBuilder.versionIncrement();
            // 返回数据库回填的新主键（DTO 的 categoryId 是 @JsonIgnore 且不会被回填）
            return JsonVO.success(newId);
        }
        return JsonVO.fail("添加失败");
    }

    @Override
    @Operation(summary = "修改费用科目")
    @PutMapping("costsubject")
    public JsonVO<Void> modifyCostSubject(@RequestBody @Valid CostSubjectDTO dto) {
        if(costSubjectService.updateCostSubject(dto)){
            redisKeyBuilder.versionIncrement();
            return JsonVO.success(null);
        }
        return JsonVO.fail("修改失败");
    }

    @Override
    @Operation(summary = "删除费用科目")
    @DeleteMapping("costsubject/{id}")
    public JsonVO<Void> deleteCostSubject(@PathVariable("id") Long id) {
        if(costSubjectService.removeCostSubject(id)){
            redisKeyBuilder.versionIncrement();
            return JsonVO.success(null);
        }
        return JsonVO.fail("删除失败");
    }
}
