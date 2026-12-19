
package com.zeroone.star.project.service.impl;

import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.j3.contracttype.ContractTypeAddDTO;
import com.zeroone.star.project.entity.ContractTypeDO;
import com.zeroone.star.project.mapper.ContractTypeMapper;
import com.zeroone.star.project.dto.j3.contracttype.ContractTypeDTO;
import com.baomidou.mybatisplus.core.conditions.update.LambdaUpdateWrapper;
import com.baomidou.mybatisplus.core.MybatisConfiguration;
import com.baomidou.mybatisplus.core.metadata.TableInfoHelper;
import org.apache.ibatis.builder.MapperBuilderAssistant;
import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import java.util.List;
import java.util.Arrays;

import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.mockito.ArgumentCaptor;
import org.springframework.test.util.ReflectionTestUtils;

import static org.assertj.core.api.Assertions.assertThat;
import static org.assertj.core.api.Assertions.assertThatThrownBy;
import static org.mockito.Mockito.*;

class ContractTypeServiceTest {

    private ContractTypeServiceImpl service;

    private ContractTypeMapper mapper;

    private UserHolder userHolder;

    // 每个测试执行前初始化
    @BeforeEach
    void setUp() {
        service = new ContractTypeServiceImpl();

        mapper = mock(ContractTypeMapper.class);
        userHolder = mock(UserHolder.class);

        ReflectionTestUtils.setField(
                service, "baseMapper", mapper);

        ReflectionTestUtils.setField(
                service, "userHolder", userHolder);

        // 初始化 MyBatis-Plus 实体表映射
        TableInfoHelper.initTableInfo(
                new MapperBuilderAssistant(
                        new MybatisConfiguration(), ""),
                ContractTypeDO.class
        );
    }

    // 构造模拟登录用户
    private void mockLoginUser() {
        UserDTO user = mock(UserDTO.class);

        when(user.getId()).thenReturn("1001");
        when(user.getUsername()).thenReturn("测试用户");

        when(userHolder.getCurrentUser()).thenReturn(user);
    }

    // 构造合法的新增参数
    private ContractTypeAddDTO createAddDTO() {
        ContractTypeAddDTO dto = new ContractTypeAddDTO();

        dto.setName("  测试合同类型  ");
        dto.setSeq(99);
        dto.setRemark("自动化测试");
        dto.setTemplateId(null);
        dto.setTemplateType(10);

        return dto;
    }

    // 测试1：正常新增
    @Test
    void testAddSuccess() {
        mockLoginUser();

        ContractTypeAddDTO dto = createAddDTO();

        when(mapper.insert(any(ContractTypeDO.class)))
                .thenAnswer(invocation -> {
                    ContractTypeDO data =
                            invocation.getArgument(0);

                    data.setContractTypeId(10001L);

                    return 1;
                });

        Long result = service.saveContractType(dto);

        assertThat(result).isEqualTo(10001L);

        ArgumentCaptor<ContractTypeDO> captor =
                ArgumentCaptor.forClass(ContractTypeDO.class);

        verify(mapper).insert(captor.capture());

        ContractTypeDO saved = captor.getValue();

        assertThat(saved.getName())
                .isEqualTo("测试合同类型");

        assertThat(saved.getSeq()).isEqualTo(99);
        assertThat(saved.getRemark()).isEqualTo("自动化测试");
        assertThat(saved.getTemplateId()).isNull();
        assertThat(saved.getTemplateType()).isEqualTo(10);
        assertThat(saved.getDeletedFlag()).isEqualTo(0);
        assertThat(saved.getCreateUserId()).isEqualTo(1001L);
        assertThat(saved.getCreateUserName())
                .isEqualTo("测试用户");
    }

    // 测试2：未登录时禁止新增
    @Test
    void testAddWithoutLogin() {
        when(userHolder.getCurrentUser())
                .thenReturn(null);

        assertThatThrownBy(() ->
                service.saveContractType(createAddDTO()))
                .isInstanceOf(IllegalStateException.class)
                .hasMessage("无法获取当前登录用户信息");

        verifyNoInteractions(mapper);
    }

    // 测试3：非法合同模板类型
    @Test
    void testAddInvalidTemplateType() {
        mockLoginUser();

        ContractTypeAddDTO dto = createAddDTO();

        dto.setTemplateType(99);

        assertThatThrownBy(() ->
                service.saveContractType(dto))
                .isInstanceOf(IllegalArgumentException.class)
                .hasMessage("合同模板类型不合法");

        verifyNoInteractions(mapper);
    }

    // 测试4：数据库插入失败
    @Test
    void testAddInsertFailure() {
        mockLoginUser();

        when(mapper.insert(any(ContractTypeDO.class)))
                .thenReturn(0);

        assertThatThrownBy(() ->
                service.saveContractType(createAddDTO()))
                .isInstanceOf(IllegalStateException.class)
                .hasMessage("新增合同类型失败");
    }


    // 构造原有合同类型记录
    private ContractTypeDO createOldData() {
        return new ContractTypeDO()
                .setContractTypeId(10001L)
                .setName("原合同类型")
                .setSeq(99)
                .setRemark("原备注")
                .setTemplateType(10)
                .setDeletedFlag(0);
    }

    // 构造修改请求
    private ContractTypeDTO createModifyDTO() {
        ContractTypeDTO dto = new ContractTypeDTO();

        dto.setContractTypeId(10001L);
        dto.setName("修改后的合同类型");
        dto.setSeq(100);
        dto.setRemark("修改测试");
        dto.setTemplateType(5);

        return dto;
    }

    // 测试5：正常修改
    @Test
    void testModifySuccess() {
        when(mapper.selectById(10001L))
                .thenReturn(createOldData());

        when(mapper.update(
                isNull(), any(LambdaUpdateWrapper.class)))
                .thenReturn(1);

        Long result =
                service.updateContractType(createModifyDTO());

        assertThat(result).isEqualTo(10001L);

        verify(mapper).selectById(10001L);

        ArgumentCaptor<LambdaUpdateWrapper> captor =
                ArgumentCaptor.forClass(LambdaUpdateWrapper.class);

        verify(mapper).update(isNull(), captor.capture());

        LambdaUpdateWrapper wrapper = captor.getValue();

        assertThat(wrapper.getSqlSet())
                .contains("name", "seq", "remark",
                        "template_id", "template_type", "update_time");

        assertThat(wrapper.getSqlSegment())
                .contains("contract_type_id", "deleted_flag");
    }

    // 测试6：修改不存在的合同类型
    @Test
    void testModifyNotExist() {
        when(mapper.selectById(10001L))
                .thenReturn(null);

        assertThatThrownBy(() ->
                service.updateContractType(createModifyDTO()))
                .isInstanceOf(IllegalArgumentException.class)
                .hasMessage("合同类型不存在或已被删除");

        verify(mapper, never()).update(
                isNull(), any(LambdaUpdateWrapper.class));
    }

    // 测试7：修改内容没有变化
    @Test
    void testModifyWithoutChanges() {
        when(mapper.selectById(10001L))
                .thenReturn(createOldData());

        ContractTypeDTO dto = createModifyDTO();

        dto.setName("原合同类型");
        dto.setSeq(99);
        dto.setRemark("原备注");
        dto.setTemplateType(10);

        Long result = service.updateContractType(dto);

        assertThat(result).isEqualTo(10001L);

        verify(mapper, never()).update(
                isNull(), any(LambdaUpdateWrapper.class));
    }

    // 测试8：修改为非法模板类型
    @Test
    void testModifyInvalidTemplateType() {
        when(mapper.selectById(10001L))
                .thenReturn(createOldData());

        ContractTypeDTO dto = createModifyDTO();

        dto.setTemplateType(99);

        assertThatThrownBy(() ->
                service.updateContractType(dto))
                .isInstanceOf(IllegalArgumentException.class)
                .hasMessage("合同模板类型不合法");

        verify(mapper, never()).update(
                isNull(), any(LambdaUpdateWrapper.class));
    }

    // 测试9：数据库更新失败
    @Test
    void testModifyUpdateFailure() {
        when(mapper.selectById(10001L))
                .thenReturn(createOldData());

        when(mapper.update(
                isNull(), any(LambdaUpdateWrapper.class)))
                .thenReturn(0);

        assertThatThrownBy(() ->
                service.updateContractType(createModifyDTO()))
                .isInstanceOf(IllegalStateException.class)
                .hasMessage("修改合同类型失败");
    }


    // 测试10：正常批量删除
    @Test
    void testRemoveSuccess() {

        List<Long> ids = List.of(10001L, 10002L);

        when(mapper.delete(any(LambdaQueryWrapper.class)))
                .thenReturn(2);

        List<Long> result =
                service.removeContractType(ids);

        assertThat(result)
                .containsExactly(10001L, 10002L);

        verify(mapper, times(1))
                .delete(any(LambdaQueryWrapper.class));
    }

    // 测试11：重复ID自动去重
    @Test
    void testRemoveDuplicateIds() {

        List<Long> ids =
                List.of(10001L, 10002L, 10001L);

        when(mapper.delete(any(LambdaQueryWrapper.class)))
                .thenReturn(2);

        List<Long> result =
                service.removeContractType(ids);

        assertThat(result)
                .containsExactly(10001L, 10002L);

        verify(mapper, times(1))
                .delete(any(LambdaQueryWrapper.class));
    }

    // 测试12：删除空列表
    @Test
    void testRemoveEmptyIds() {

        assertThatThrownBy(() ->
                service.removeContractType(List.of()))
                .isInstanceOf(IllegalArgumentException.class)
                .hasMessage("请选择要删除的合同类型");

        verifyNoInteractions(mapper);
    }

    // 测试13：删除null列表
    @Test
    void testRemoveNullIds() {

        assertThatThrownBy(() ->
                service.removeContractType(null))
                .isInstanceOf(IllegalArgumentException.class)
                .hasMessage("请选择要删除的合同类型");

        verifyNoInteractions(mapper);
    }

    // 测试14：删除非法ID
    @Test
    void testRemoveInvalidIds() {

        assertThatThrownBy(() ->
                service.removeContractType(
                        List.of(10001L, -1L)))
                .isInstanceOf(IllegalArgumentException.class)
                .hasMessage("合同类型ID不合法");

        assertThatThrownBy(() ->
                service.removeContractType(
                        List.of(10001L, 0L)))
                .isInstanceOf(IllegalArgumentException.class)
                .hasMessage("合同类型ID不合法");

        assertThatThrownBy(() ->
                service.removeContractType(
                        Arrays.asList(10001L, null)))
                .isInstanceOf(IllegalArgumentException.class)
                .hasMessage("合同类型ID不合法");

        verifyNoInteractions(mapper);
    }

    // 测试15：实际删除数量不一致
    @Test
    void testRemovePartialFailure() {

        List<Long> ids = List.of(10001L, 10002L);

        // 模拟两条记录中只有一条删除成功
        when(mapper.delete(any(LambdaQueryWrapper.class)))
                .thenReturn(1);

        assertThatThrownBy(() ->
                service.removeContractType(ids))
                .isInstanceOf(IllegalStateException.class)
                .hasMessage(
                        "部分合同类型不存在或已被删除，批量删除失败");

        verify(mapper, times(1))
                .delete(any(LambdaQueryWrapper.class));
    }
}
