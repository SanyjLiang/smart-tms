package com.zeroone.star.project.j3.customsbroker;

import io.swagger.v3.oas.annotations.parameters.RequestBody;
import jakarta.validation.Valid;
import org.springdoc.core.annotations.ParameterObject;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.customsbroker.CustomsBrokerAddDTO;
import com.zeroone.star.project.dto.j3.customsbroker.CustomsBrokerDTO;
import com.zeroone.star.project.query.j3.customsbroker.CustomsBrokerQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j3.customsbroker.CustomsBrokerVO;
import org.springframework.web.bind.annotation.RequestParam;

import java.util.List;

/**
 * <p>
 * 描述：报关行接口定义
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j6
 * @since 2026-11-17
 */
public interface CustomsBrokerApis {

    /**
     * 获取报关行列表（条件+分页）
     *
     * @param query 查询条件
     * @return 分页列表
     */
    JsonVO<PageDTO<CustomsBrokerVO>> queryCustomsBrokerList(@Valid @ParameterObject CustomsBrokerQuery query);

    /**
     * 新增报关行
     *
     * @param dto 新增数据
     * @return 新增数据编号
     */
    JsonVO<Long> addCustomsBroker(@Valid CustomsBrokerAddDTO dto);

    /**
     * 修改报关行
     *
     * @param dto 修改数据
     * @return 修改数据编号
     */
    JsonVO<Long> modifyCustomsBroker(@Valid @RequestBody CustomsBrokerDTO dto);

    /**
     * 删除报关行
     *
     * @param ids 要删除数据的编号
     * @return 删除数据编号
     */
    JsonVO<List<Long>> removeCustomsBroker(@RequestParam("ids")List<Long> ids);
}
