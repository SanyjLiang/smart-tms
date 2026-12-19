package com.zeroone.star.j9.transport;

import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.fasterxml.jackson.databind.ObjectMapper;
import com.zeroone.star.j9.transport.contract.mapper.*;
import com.zeroone.star.j9.transport.contract.service.*;
import org.springframework.web.server.ResponseStatusException;
import com.zeroone.star.j9.transport.waybill.entity.WaybillExceptionDO;
import com.zeroone.star.j9.transport.waybill.mapper.WaybillExceptionMapper;
import com.zeroone.star.j9.transport.waybill.service.impl.WaybillExceptionServiceImpl;
import com.zeroone.star.project.components.user.*;
import com.zeroone.star.project.dto.j9.waybill.WaybillExceptionAddDTO;
import com.zeroone.star.project.query.j9.contract.ContractQuery;
import com.zeroone.star.project.query.j9.waybill.WaybillExceptionQuery;
import com.zeroone.star.project.vo.j9.contract.ContractVO.ContractFileVO;
import jakarta.validation.*;
import org.junit.jupiter.api.Test;
import org.mockito.ArgumentCaptor;

import java.time.*;
import java.util.*;
import static org.junit.jupiter.api.Assertions.*;
import static org.mockito.Mockito.*;

class TransportServiceTest {
    private static final Validator VALIDATOR = Validation.buildDefaultValidatorFactory().getValidator();
    private final UserHolder context = mock(UserHolder.class);
    private final WaybillExceptionMapper exceptions = mock(WaybillExceptionMapper.class);
    private final ContractMapper contracts = mock(ContractMapper.class);
    private final UserDTO user = UserDTO.builder().id("6").username("智运")
            .enterpriseId(1L).userType(2).build();

    TransportServiceTest() { when(context.getCurrentUser()).thenReturn(user); }

    private WaybillExceptionServiceImpl exceptionService() {
        return new WaybillExceptionServiceImpl(exceptions, context, VALIDATOR);
    }
    private WaybillExceptionAddDTO addDto() {
        WaybillExceptionAddDTO dto = new WaybillExceptionAddDTO();
        dto.setWaybillId(15L); dto.setExceptionType(10); dto.setExceptionMessage("位置异常");
        return dto;
    }
    private ContractAttachmentService attachmentService() {
        return new ContractAttachmentService(contracts, new ObjectMapper(), "http://localhost/file/");
    }
    private ContractQuery contractQuery() {
        ContractQuery query = new ContractQuery();
        query.setPageIndex(1);
        query.setPageSize(15);
        return query;
    }
    private ContractServiceImpl contractService() {
        ContractServiceImpl impl = new ContractServiceImpl();
        org.springframework.test.util.ReflectionTestUtils.setField(impl, "mapper", contracts);
        org.springframework.test.util.ReflectionTestUtils.setField(impl, "attachments", attachmentService());
        org.springframework.test.util.ReflectionTestUtils.setField(impl, "userHolder", context);
        org.springframework.test.util.ReflectionTestUtils.setField(impl, "validator", VALIDATOR);
        return impl;
    }
    private ContractListRow row(long id, String files) {
        ContractListRow row = new ContractListRow(); row.setContractId(id); row.setContractFile(files);
        return row;
    }

    @Test void driverCanAddAndCreatorComesFromAuthenticatedIdentity() {
        when(exceptions.countAccessibleWaybill(15L, 1L)).thenReturn(1L);
        when(exceptions.insert(any(WaybillExceptionDO.class))).thenAnswer(call -> {
            WaybillExceptionDO entity = call.getArgument(0); entity.setExceptionId(900L); return 1;
        });
        assertEquals(900L, exceptionService().addWaybillException(addDto()));
        ArgumentCaptor<WaybillExceptionDO> capture = ArgumentCaptor.forClass(WaybillExceptionDO.class);
        verify(exceptions).insert(capture.capture());
        WaybillExceptionDO entity = capture.getValue();
        assertEquals(2, entity.getCreateUserType()); assertEquals(6L, entity.getCreateUserId());
        assertEquals("智运", entity.getCreateUserName()); assertEquals(0, entity.getDeletedFlag());
        assertNotNull(entity.getCreateTime()); assertEquals(entity.getCreateTime(), entity.getUpdateTime());
    }
    @Test void invalidTypeNeverWritesToDatabase() {
        WaybillExceptionAddDTO dto = addDto(); dto.setExceptionType(15);
        assertThrows(ConstraintViolationException.class, () -> exceptionService().addWaybillException(dto));
        verifyNoInteractions(exceptions);
    }
    @Test void oversizedMessageIsRejected() {
        WaybillExceptionAddDTO dto = addDto(); dto.setExceptionMessage("x".repeat(1001));
        assertThrows(ConstraintViolationException.class, () -> exceptionService().addWaybillException(dto));
        verifyNoInteractions(exceptions);
    }
    @Test void inaccessibleWaybillCannotReceiveException() {
        assertThrows(com.zeroone.star.project.exception.BusinessException.class, () -> exceptionService().addWaybillException(addDto()));
        verify(exceptions, never()).insert(any(WaybillExceptionDO.class));
    }
    @Test void unsuccessfulInsertDoesNotReportSuccess() {
        when(exceptions.countAccessibleWaybill(15L, 1L)).thenReturn(1L);
        assertThrows(com.zeroone.star.project.exception.BusinessException.class, () -> exceptionService().addWaybillException(addDto()));
    }
    @Test void invalidCreatorIdDoesNotWrite() {
        user.setId("invalid"); when(exceptions.countAccessibleWaybill(15L, 1L)).thenReturn(1L);
        assertThrows(com.zeroone.star.project.exception.BusinessException.class, () -> exceptionService().addWaybillException(addDto()));
        verify(exceptions, never()).insert(any(WaybillExceptionDO.class));
    }
    @Test void existingWaybillWithNoExceptionsReturnsEmptyList() {
        WaybillExceptionQuery query = new WaybillExceptionQuery(); query.setWaybillId(15L);
        when(exceptions.countAccessibleWaybill(15L, 1L)).thenReturn(1L);
        when(exceptions.selectExceptionList(15L, 1L)).thenReturn(List.of());
        assertEquals(List.of(), exceptionService().getExceptionListByWaybillId(query));
    }
    @Test void explicitPaginationIsAccepted() {
        ContractQuery query = contractQuery();
        assertEquals(1, query.getPageIndex()); assertEquals(15, query.getPageSize());
        assertTrue(VALIDATOR.validate(query).isEmpty());
    }
    @Test void invalidPaginationNeverQueries() {
        ContractQuery query = contractQuery(); query.setPageIndex(0);
        assertThrows(ConstraintViolationException.class, () -> contractService().queryContractList(query));
        verifyNoInteractions(contracts);
    }
    @Test void reversedDatesAreRejected() {
        ContractQuery query = contractQuery(); query.setCreateTime(List.of(LocalDate.of(2026,11,2), LocalDate.of(2026,11,1)));
        assertThrows(com.zeroone.star.project.exception.BusinessException.class, () -> contractService().queryContractList(query));
        verifyNoInteractions(contracts);
    }
    @Test void incompleteDateRangeIsRejected() {
        ContractQuery query = contractQuery(); query.setCreateTime(List.of(LocalDate.of(2026,11,1)));
        assertThrows(com.zeroone.star.project.exception.BusinessException.class, () -> contractService().queryContractList(query));
    }
    @Test void endDateIncludesEntireDayAndEmptyRowsRemainArray() {
        ContractQuery query = contractQuery(); query.setCreateTime(List.of(LocalDate.of(2026,11,1), LocalDate.of(2026,11,30)));
        when(contracts.selectContractPage(any(), eq(query), eq(1L), any(), any()))
                .thenAnswer(call -> call.getArgument(0));
        var result = contractService().queryContractList(query);
        assertEquals(List.of(), result.getRows()); assertEquals(0L, result.getTotal());
        verify(contracts).selectContractPage(any(), eq(query), eq(1L),
                eq(LocalDate.of(2026,11,1).atStartOfDay()), eq(LocalDate.of(2026,12,1).atStartOfDay()));
    }
    @Test void contractProjectionConvertsDateAndJoinedNames() {
        ContractListRow row = row(2, null); row.setExpirationDate(LocalDateTime.of(2027,1,1,12,0));
        row.setContractTypeName("公路运输合同"); row.setResponsibleUserName("负责人");
        Page<ContractListRow> page = new Page<>(1,15); page.setTotal(1); page.setRecords(List.of(row));
        when(contracts.selectContractPage(any(), any(), eq(1L), isNull(), isNull())).thenReturn(page);
        var result = contractService().queryContractList(contractQuery());
        assertEquals(1L, result.getTotal()); assertEquals(1L, result.getPages());
        assertEquals(LocalDate.of(2027,1,1), result.getRows().get(0).getExpirationDate());
        assertEquals("负责人", result.getRows().get(0).getResponsibleUserName());
        assertEquals(List.of(), result.getRows().get(0).getContractFile());
    }
    @Test void attachmentMetadataIsFetchedOnceForWholePage() {
        ContractFileVO stored = new ContractFileVO(); stored.setFileId(151L);
        stored.setFileKey("pr/contract/a.pdf"); stored.setFileName("a.pdf"); stored.setFileSize(1778686L);
        when(contracts.selectFiles(anyList(), anyList())).thenReturn(List.of(stored));
        var result = attachmentService().resolve(List.of(row(1,"151"), row(2,"151,152")));
        assertEquals("a.pdf", result.get(1L).get(0).getFileName());
        assertEquals("http://localhost/file/pr/contract/a.pdf", result.get(1L).get(0).getFileUrl());
        assertEquals(2, result.get(2L).size());
        verify(contracts, times(1)).selectFiles(eq(List.of(151L,152L)), eq(List.of()));
    }
    @Test void storedJsonAttachmentPreservesExplicitUrl() {
        when(contracts.selectFiles(anyList(), anyList())).thenReturn(List.of());
        String json = "[{\"fileId\":151,\"folderType\":7,\"fileName\":\"2026.iwsds-1.33.pdf\",\"fileSize\":1778686,\"fileType\":\"pdf\",\"fileKey\":\"pr/contract/a.pdf\",\"creatorId\":6,\"creatorName\":\"智运\",\"fileUrl\":\"http://localhost/file/pr/contract/a.pdf\"}]";
        var file = attachmentService().resolve(List.of(row(2,json))).get(2L).get(0);
        assertEquals(151L, file.getFileId()); assertEquals(7, file.getFolderType());
        assertEquals("智运", file.getCreatorName()); assertEquals(1778686L,file.getFileSize());
        assertEquals("http://localhost/file/pr/contract/a.pdf",file.getFileUrl());
    }
    @Test void emptyAttachmentsAvoidDatabaseLookup() {
        var result = attachmentService().resolve(List.of(row(1,null), row(2,"[]")));
        assertTrue(result.get(1L).isEmpty()); assertTrue(result.get(2L).isEmpty());
        verifyNoInteractions(contracts);
    }
    @Test void malformedStoredJsonIsReported() {
        assertThrows(com.zeroone.star.project.exception.BusinessException.class,
                () -> attachmentService().resolve(List.of(row(1,"[bad"))));
    }
    @Test void unauthenticatedRequestIsRejected() {
        when(context.getCurrentUser()).thenReturn(null);
        assertThrows(com.zeroone.star.project.exception.BusinessException.class, () -> contractService().queryContractList(contractQuery()));
    }
    @Test void missingEnterpriseNeverQueriesEitherMapper() {
        user.setEnterpriseId(null);
        assertThrows(com.zeroone.star.project.exception.BusinessException.class, () -> contractService().queryContractList(contractQuery()));
        assertThrows(com.zeroone.star.project.exception.BusinessException.class, () -> exceptionService().addWaybillException(addDto()));
        verifyNoInteractions(contracts, exceptions);
    }

}
