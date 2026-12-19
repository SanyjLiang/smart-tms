package com.zeroone.star.project.j2.sm.sc;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sm.sc.SystemConfigAddDTO;
import com.zeroone.star.project.dto.j2.sm.sc.SystemConfigUpdateDTO;
import com.zeroone.star.project.query.j2.sm.sc.SystemConfigQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j2.sm.sc.SystemConfigVO;
import jakarta.validation.Valid;

/**
 * <p>
 * 描述：系统参数接口声明（系统设置 -> 系统参数，共 5 个接口）
 * </p>
 */
public interface SystemConfigApis {

    /**
     * 获取系统参数列表（条件 + 分页）
     * 列表里每条数据都是完整数据，可直接用于修改弹窗的回填
     *
     * @param query 查询条件：参数名称、参数键，外加分页参数
     * @return 分页结果，rows 里是系统参数完整数据
     */
    JsonVO<PageDTO<SystemConfigVO>> querySystemConfigPage(@Valid SystemConfigQuery query);

    /**
     * 获取指定系统参数（按参数键查）
     * 用于系统中其他地方按固定键取值，例如取万能密码、取上传地址前缀
     *
     * @param configKey 参数键，全局唯一
     * @return 单条系统参数完整数据，键不存在时成功但 data 为 null
     */
    JsonVO<SystemConfigVO> querySystemConfigByKey(String configKey);

    /**
     * 新增系统参数
     *
     * @param addDTO 新增数据：参数名称、参数键、参数值、备注
     * @return 受影响行数，大于 0 表示新增成功
     */
    JsonVO<Long> addSystemConfig(@Valid SystemConfigAddDTO addDTO);

    /**
     * 修改系统参数
     * 参数键是唯一标识，编辑时不可修改，所以修改内容只含名称、值、备注
     *
     * @param updateDTO 修改数据：系统参数ID + 参数名称、参数值、备注
     * @return 受影响行数，大于 0 表示修改成功
     */
    JsonVO<Long> modifySystemConfig(@Valid SystemConfigUpdateDTO updateDTO);

    /**
     * 删除系统参数
     *
     * @param systemConfigId 系统参数ID
     * @return 受影响行数，大于 0 表示删除成功
     */
    JsonVO<Long> removeSystemConfig(Long systemConfigId);
}
